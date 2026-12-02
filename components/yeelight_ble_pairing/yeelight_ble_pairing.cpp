#include "yeelight_ble_pairing.h"
#include "esphome/core/helpers.h"
#include "esphome/core/log.h"

#ifdef USE_ESP32

#include <cinttypes>
#include <string>
#include <cstring>

namespace esphome::yeelight_ble_pairing {

ESPHOME_LOG_TAG(TAG, "yeelight_ble_pairing");

static constexpr uint16_t SERVICE_UUID = 0xFE95;
static constexpr uint16_t CHAR_AUTH = 0x0001;
static constexpr uint16_t CHAR_AUTH_INIT = 0x0010;
static constexpr uint16_t CHAR_BEACON_KEY = 0x0014;

// Value handles get_beacon_key.py uses without discovery, the same on every remote it supports. A fallback for
// ESP-IDF releases which reject the discovery responses of these remotes (5.5.6 and later, the stricter handle
// checks are in 6.x as well).
static constexpr uint16_t FIXED_HANDLE_AUTH = 0x0003;
static constexpr uint16_t FIXED_HANDLE_AUTH_CCCD = 0x0004;
static constexpr uint16_t FIXED_HANDLE_AUTH_INIT = 0x0013;
static constexpr uint16_t FIXED_HANDLE_BEACON_KEY = 0x0019;

// Mi "register" handshake, see get_beacon_key.py of custom-components/ble_monitor
static constexpr uint8_t MI_KEY1[4] = {0x90, 0xCA, 0x85, 0xDE};
static constexpr uint8_t MI_KEY2[4] = {0x92, 0xAB, 0x54, 0xFA};

static constexpr uint16_t FRAME_CONTROL_SOLICITED = 0x0200;  // the device asks to be bound (pairing mode)

static constexpr size_t BEACON_KEY_SIZE = 12;
/// get_beacon_key.py waits this long for the answer to the token, then continues anyway
static constexpr uint32_t TOKEN_ANSWER_TIMEOUT_MS = 10000;
static constexpr const char *TOKEN_ANSWER_TIMEOUT = "token_answer";
static constexpr const char *PAIRING_DEADLINE = "pairing_deadline";

std::vector<YeelightBlePairing *>
    YeelightBlePairing::instances_;  // NOLINT(cppcoreguidelines-avoid-non-const-global-variables)

/// RC4, the symmetric cipher(key, input) of get_beacon_key.py
static void rc4(const uint8_t *key, size_t key_len, const uint8_t *in, size_t len, uint8_t *out) {
  uint8_t s[256];
  for (int i = 0; i < 256; i++)
    s[i] = static_cast<uint8_t>(i);
  uint8_t j = 0;
  for (int i = 0; i < 256; i++) {
    j = static_cast<uint8_t>(j + s[i] + key[i % key_len]);
    std::swap(s[i], s[j]);
  }
  uint8_t a = 0, b = 0;
  for (size_t k = 0; k < len; k++) {
    a = static_cast<uint8_t>(a + 1);
    b = static_cast<uint8_t>(b + s[a]);
    std::swap(s[a], s[b]);
    out[k] = in[k] ^ s[static_cast<uint8_t>(s[a] + s[b])];
  }
}

/// Byte i of the MAC address, least significant first (the reversed MAC of get_beacon_key.py)
static uint8_t mac_byte(uint64_t address, int i) { return static_cast<uint8_t>(address >> (8 * i)); }

static const char *format_address(uint64_t address, char *buf) {
  const uint8_t mac[6] = {mac_byte(address, 5), mac_byte(address, 4), mac_byte(address, 3),
                          mac_byte(address, 2), mac_byte(address, 1), mac_byte(address, 0)};
  return format_mac_addr_upper(mac, buf);
}

void YeelightBlePairing::setup() {
  instances_.push_back(this);
  this->pref_ = global_preferences->make_preference<StoredRemote>(
      fnv1_hash_extend(fnv1_hash("yeelight_ble_pairing"), this->preference_name_), true);

  const uint64_t configured = this->remote_->get_address();
  StoredRemote stored{};
  bool use_stored = this->pref_.load(&stored);
  if (use_stored && stored.address != 0 && !this->remote_->supports_product_id(stored.product_id)) {
    // The id of the pairing block now refers to another type of device
    ESP_LOGW(TAG, "Ignoring the stored pairing of product 0x%04X, which this device does not support",
             stored.product_id);
    use_stored = false;
  }
  if (!use_stored) {
    // Nothing paired or forgotten yet: the device from YAML, if any
    this->publish_remote_mac_(configured);
    this->publish_status_(configured != 0 ? "Configured in YAML" : "No remote");
    return;
  }

  // The flash record takes precedence over YAML
  char addr_buf[MAC_ADDRESS_PRETTY_BUFFER_SIZE];
  if (configured != 0 && stored.address == 0) {
    ESP_LOGW(TAG, "Remote %s from YAML was forgotten at runtime, pair it again to use it",
             format_address(configured, addr_buf));
  } else if (configured != 0 && stored.address != configured) {
    ESP_LOGW(TAG, "Stored pairing overrides mac_address %s and bindkey from YAML",
             format_address(configured, addr_buf));
  }
  if (stored.address != 0) {
    this->remote_->set_remote(stored.address, stored.beacon_key);
    this->publish_remote_mac_(stored.address);
    this->publish_status_("Paired");
  } else {
    this->remote_->set_remote(0, nullptr);
    this->publish_remote_mac_(0);
    this->publish_status_("No remote");
  }
}

void YeelightBlePairing::dump_config() {
  ESP_LOGCONFIG(TAG,
                "Yeelight BLE pairing:\n"
                "  Preference: %s\n"
                "  Timeout: %" PRIu32 " ms",
                this->preference_name_, this->timeout_);
  LOG_TEXT_SENSOR("  ", "Status", this->status_);
  LOG_TEXT_SENSOR("  ", "Remote MAC", this->remote_mac_);
}

void YeelightBlePairing::start_pairing() {
  if (this->state_ != PairingState::IDLE) {
    ESP_LOGW(TAG, "Pairing already in progress");
    return;
  }
  if (this->client_used_by_other_() || this->parent()->state() != esp32_ble_tracker::ClientState::IDLE) {
    // Two handshakes on one connection would store the key of one device for the other
    ESP_LOGW(TAG, "The BLE client is busy, try again when the other pairing is finished");
    this->publish_status_("BLE client busy, try again later");
    return;
  }
  this->candidate_ = 0;
  this->auth_write_acks_ = 0;
  this->state_ = PairingState::SEARCHING;
  this->set_timeout(PAIRING_DEADLINE, this->timeout_, [this]() {
    this->fail_(this->state_ == PairingState::SEARCHING ? "No remote in pairing mode found" : "Pairing timed out");
  });
  ESP_LOGI(TAG, "Pairing started, waiting %" PRIu32 " s for a remote in pairing mode. %s", this->timeout_ / 1000,
           this->remote_->pairing_hint());
  this->publish_status_((std::string("Searching. ") + this->remote_->pairing_hint()).c_str());
}

bool YeelightBlePairing::client_used_by_other_() {
  for (auto *other : instances_) {
    if (other != this && other->parent() == this->parent() && other->is_pairing())
      return true;
  }
  return false;
}

void YeelightBlePairing::forget() {
  if (this->state_ != PairingState::IDLE)
    this->fail_("Pairing aborted");
  StoredRemote empty{};
  this->pref_.save(&empty);
  global_preferences->sync();
  this->remote_->set_remote(0, nullptr);
  this->publish_remote_mac_(0);
  this->publish_status_("No remote");
  ESP_LOGI(TAG, "Remote forgotten");
}

bool YeelightBlePairing::parse_device(const ble_device_base::ESPBTDevice &device) {
  // Only listen while pairing was requested, so other lamps don't grab the remote
  if (this->state_ != PairingState::SEARCHING)
    return false;

  for (const auto &service_data : device.get_service_datas()) {
    if (!service_data.uuid.contains(0x95, 0xFE))
      continue;
    const auto &raw = service_data.data;
    if (raw.size() < 5)
      continue;
    const uint16_t frame_control = raw[0] | (raw[1] << 8);
    const uint16_t product_id = raw[2] | (raw[3] << 8);
    // Only the plain header is read, so frames with the encryption bit set are fine as well
    if ((frame_control & FRAME_CONTROL_SOLICITED) == 0)
      continue;
    if (!this->remote_->supports_product_id(product_id))
      continue;

    this->candidate_ = device.address_uint64();
    this->product_id_ = product_id;
    char addr_buf[MAC_ADDRESS_PRETTY_BUFFER_SIZE];
    ESP_LOGI(TAG, "Remote %s (product 0x%04X) in pairing mode, RSSI %d, connecting", device.address_str_to(addr_buf),
             product_id, device.get_rssi());
    this->publish_status_("Remote found, connecting");

    // The BLE client connects on the remote's next advertisement
    this->parent()->set_address(this->candidate_);
    this->parent()->set_remote_addr_type(device.get_address_type());
    this->parent()->set_auto_connect(true);
    this->state_ = PairingState::CONNECTING;
    // The handshake gets the full timeout, however long the search took
    this->set_timeout(PAIRING_DEADLINE, this->timeout_, [this]() { this->fail_("Pairing timed out"); });
    return true;
  }
  return false;
}

void YeelightBlePairing::write_(uint16_t handle, const uint8_t *data, uint16_t len) {
  uint8_t buf[16];
  memcpy(buf, data, len);
  auto status = esp_ble_gattc_write_char(this->parent()->get_gattc_if(), this->parent()->get_conn_id(), handle, len,
                                         buf, ESP_GATT_WRITE_TYPE_RSP, ESP_GATT_AUTH_REQ_NONE);
  if (status != ESP_OK) {
    ESP_LOGW(TAG, "Write to handle 0x%04X failed, error %d", handle, status);
    this->fail_("Writing to the remote failed");
  }
}

void YeelightBlePairing::gattc_event_handler(esp_gattc_cb_event_t event, esp_gatt_if_t gattc_if,
                                             esp_ble_gattc_cb_param_t *param) {
  if (this->state_ == PairingState::IDLE || this->state_ == PairingState::SEARCHING)
    return;
  // Only the connection to the device found by this block
  if (this->parent()->get_address() != this->candidate_)
    return;

  switch (event) {
    case ESP_GATTC_OPEN_EVT: {
      if (param->open.status != ESP_GATT_OK) {
        // The client retries on the next advertisement until the timeout expires
        ESP_LOGW(TAG, "Connection failed, status %d, retrying", param->open.status);
      }
      break;
    }

    case ESP_GATTC_SEARCH_CMPL_EVT: {
      if (this->state_ != PairingState::CONNECTING)
        break;
      // The client marked the node established; keep the GATT services alive until the handshake is done,
      // otherwise the client releases them and enabling notifications is skipped.
      this->node_state = esp32_ble_tracker::ClientState::CONNECTED;
      ESP_LOGD(TAG, "Service discovery finished, status %d", param->search_cmpl.status);
      this->fixed_handles_ = !this->find_handles_(gattc_if);
      if (this->fixed_handles_) {
        // ESP-IDF 5.5.6 rejects the discovery responses of these remotes and drops the GATT cache
        ESP_LOGW(TAG, "Xiaomi service not discovered (status %d), using the handles of get_beacon_key.py",
                 param->search_cmpl.status);
        this->handle_auth_ = FIXED_HANDLE_AUTH;
        this->handle_auth_init_ = FIXED_HANDLE_AUTH_INIT;
        this->handle_beacon_key_ = FIXED_HANDLE_BEACON_KEY;
      }

      for (auto &byte : this->token_)
        byte = static_cast<uint8_t>(random_uint32());

      ESP_LOGD(TAG, "Connected, starting the handshake");
      this->publish_status_("Connected, authenticating");
      this->state_ = PairingState::INIT_SENT;
      this->write_(this->handle_auth_init_, MI_KEY1, sizeof(MI_KEY1));
      break;
    }

    case ESP_GATTC_WRITE_CHAR_EVT: {
      if (param->write.status != ESP_GATT_OK) {
        ESP_LOGW(TAG, "Write to handle 0x%04X rejected, status %d", param->write.handle, param->write.status);
        this->fail_("The remote rejected a write");
        break;
      }
      if (param->write.handle == this->handle_auth_init_ && this->state_ == PairingState::INIT_SENT) {
        this->state_ = PairingState::NOTIFY_PENDING;
        if (this->parent()->register_for_notify(this->handle_auth_) != ESP_OK) {
          this->fail_("Enabling notifications failed");
          break;
        }
        if (this->fixed_handles_) {
          // Without a GATT cache the BLE client cannot find the descriptor (it logs a warning about
          // esp_ble_gattc_get_descr_by_char_handle), so enable notifications directly
          uint8_t notify_on[2] = {0x01, 0x00};
          auto status = esp_ble_gattc_write_char_descr(this->parent()->get_gattc_if(), this->parent()->get_conn_id(),
                                                       FIXED_HANDLE_AUTH_CCCD, sizeof(notify_on), notify_on,
                                                       ESP_GATT_WRITE_TYPE_RSP, ESP_GATT_AUTH_REQ_NONE);
          if (status != ESP_OK)
            this->fail_("Enabling notifications failed");
        }
      } else if (param->write.handle == this->handle_auth_) {
        // First acknowledgement: the token, second: MI_KEY2. Only after the second the key can be read.
        this->auth_write_acks_++;
        if (this->state_ == PairingState::KEY_SENT && this->auth_write_acks_ >= 2) {
          this->state_ = PairingState::READING_KEY;
          auto status = esp_ble_gattc_read_char(this->parent()->get_gattc_if(), this->parent()->get_conn_id(),
                                                this->handle_beacon_key_, ESP_GATT_AUTH_REQ_NONE);
          if (status != ESP_OK)
            this->fail_("Reading the beacon key failed");
        }
      }
      break;
    }

    case ESP_GATTC_WRITE_DESCR_EVT: {
      // The BLE client enabled notifications on the auth characteristic
      if (this->state_ != PairingState::NOTIFY_PENDING)
        break;
      if (param->write.status != ESP_GATT_OK) {
        this->fail_("Enabling notifications failed");
        break;
      }
      const uint64_t a = this->candidate_;
      const uint8_t pid_lo = this->product_id_ & 0xFF;
      const uint8_t mix_a[8] = {mac_byte(a, 0), mac_byte(a, 2), mac_byte(a, 5), pid_lo,
                                pid_lo,         mac_byte(a, 4), mac_byte(a, 5), mac_byte(a, 1)};
      uint8_t encrypted[sizeof(this->token_)];
      rc4(mix_a, sizeof(mix_a), this->token_, sizeof(this->token_), encrypted);
      this->state_ = PairingState::TOKEN_SENT;
      this->write_(this->handle_auth_, encrypted, sizeof(encrypted));
      // Like get_beacon_key.py: continue without the answer when it doesn't arrive
      this->set_timeout(TOKEN_ANSWER_TIMEOUT, TOKEN_ANSWER_TIMEOUT_MS, [this]() {
        if (this->state_ != PairingState::TOKEN_SENT)
          return;
        ESP_LOGW(TAG, "No answer to the token, continuing anyway");
        this->send_key2_();
      });
      break;
    }

    case ESP_GATTC_NOTIFY_EVT: {
      if (param->notify.handle != this->handle_auth_ || this->state_ != PairingState::TOKEN_SENT)
        break;
      const uint64_t a = this->candidate_;
      const uint8_t pid_lo = this->product_id_ & 0xFF;
      const uint8_t pid_hi = this->product_id_ >> 8;
      const uint8_t mix_a[8] = {mac_byte(a, 0), mac_byte(a, 2), mac_byte(a, 5), pid_lo,
                                pid_lo,         mac_byte(a, 4), mac_byte(a, 5), mac_byte(a, 1)};
      const uint8_t mix_b[8] = {mac_byte(a, 0), mac_byte(a, 2), mac_byte(a, 5), pid_hi,
                                mac_byte(a, 4), mac_byte(a, 0), mac_byte(a, 5), pid_lo};
      this->cancel_timeout(TOKEN_ANSWER_TIMEOUT);
      if (param->notify.value_len == sizeof(this->token_)) {
        uint8_t tmp[sizeof(this->token_)], check[sizeof(this->token_)];
        rc4(mix_a, sizeof(mix_a), param->notify.value, param->notify.value_len, tmp);
        rc4(mix_b, sizeof(mix_b), tmp, sizeof(tmp), check);
        if (memcmp(check, this->token_, sizeof(this->token_)) != 0) {
          ESP_LOGW(TAG, "The remote's answer does not match the token, continuing anyway");
        }
      }
      this->send_key2_();
      break;
    }

    case ESP_GATTC_READ_CHAR_EVT: {
      if (param->read.handle != this->handle_beacon_key_ || this->state_ != PairingState::READING_KEY)
        break;
      if (param->read.status != ESP_GATT_OK || param->read.value_len < BEACON_KEY_SIZE) {
        ESP_LOGW(TAG, "Reading the beacon key failed, status %d, length %u", param->read.status, param->read.value_len);
        this->fail_("Reading the beacon key failed");
        break;
      }
      uint8_t beacon_key[BEACON_KEY_SIZE];
      rc4(this->token_, sizeof(this->token_), param->read.value, BEACON_KEY_SIZE, beacon_key);
      this->finish_(beacon_key);
      break;
    }

    case ESP_GATTC_DISCONNECT_EVT: {
      if (this->state_ > PairingState::CONNECTING)
        this->fail_("The remote disconnected");
      break;
    }

    default:
      break;
  }
}

void YeelightBlePairing::send_key2_() {
  uint8_t key2[sizeof(MI_KEY2)];
  rc4(this->token_, sizeof(this->token_), MI_KEY2, sizeof(MI_KEY2), key2);
  this->state_ = PairingState::KEY_SENT;
  this->write_(this->handle_auth_, key2, sizeof(key2));
}

/// Looks the characteristics up in the GATT cache of ESP-IDF and logs what the remote offers.
bool YeelightBlePairing::find_handles_(esp_gatt_if_t gattc_if) {
  const uint16_t conn_id = this->parent()->get_conn_id();
  uint16_t start = 0x0001;
  uint16_t end = 0xFFFF;

  esp_bt_uuid_t service_uuid{};
  service_uuid.len = ESP_UUID_LEN_16;
  service_uuid.uuid.uuid16 = SERVICE_UUID;
  esp_gattc_service_elem_t service{};
  uint16_t count = 1;
  auto status = esp_ble_gattc_get_service(gattc_if, conn_id, &service_uuid, &service, &count, 0);
  if (status == ESP_GATT_OK && count > 0) {
    start = service.start_handle;
    end = service.end_handle;
    ESP_LOGD(TAG, "Service FE95: handles 0x%04X-0x%04X", start, end);
  } else {
    ESP_LOGD(TAG, "Service FE95 not found (status %d, count %u), searching all handles", status, count);
  }

  // Log every characteristic in the range, helps when a remote differs
  for (uint16_t offset = 0;; offset++) {
    esp_gattc_char_elem_t chr{};
    count = 1;
    status = esp_ble_gattc_get_all_char(gattc_if, conn_id, start, end, &chr, &count, offset);
    if (status != ESP_GATT_OK || count == 0)
      break;
    if (chr.uuid.len == ESP_UUID_LEN_16) {
      ESP_LOGD(TAG, "  characteristic 0x%04X at handle 0x%04X, properties 0x%02X", chr.uuid.uuid.uuid16,
               chr.char_handle, chr.properties);
    } else {
      ESP_LOGD(TAG, "  characteristic (%u byte UUID) at handle 0x%04X, properties 0x%02X", chr.uuid.len,
               chr.char_handle, chr.properties);
    }
  }

  auto find = [&](uint16_t uuid16, uint16_t *handle) {
    esp_bt_uuid_t uuid{};
    uuid.len = ESP_UUID_LEN_16;
    uuid.uuid.uuid16 = uuid16;
    esp_gattc_char_elem_t chr{};
    uint16_t found = 1;
    auto result = esp_ble_gattc_get_char_by_uuid(gattc_if, conn_id, start, end, uuid, &chr, &found);
    if (result != ESP_GATT_OK || found == 0) {
      ESP_LOGD(TAG, "Characteristic 0x%04X not found (status %d)", uuid16, result);
      return false;
    }
    *handle = chr.char_handle;
    return true;
  };
  bool ok = find(CHAR_AUTH, &this->handle_auth_);
  ok &= find(CHAR_AUTH_INIT, &this->handle_auth_init_);
  ok &= find(CHAR_BEACON_KEY, &this->handle_beacon_key_);
  return ok;
}

void YeelightBlePairing::finish_(const uint8_t *beacon_key) {
  StoredRemote stored{};
  stored.address = this->candidate_;
  memcpy(stored.beacon_key, beacon_key, BEACON_KEY_SIZE);
  stored.product_id = this->product_id_;
  this->pref_.save(&stored);
  global_preferences->sync();

  this->remote_->set_remote(this->candidate_, beacon_key);
  this->state_ = PairingState::IDLE;
  this->cancel_timeout(TOKEN_ANSWER_TIMEOUT);
  this->cancel_timeout(PAIRING_DEADLINE);
  this->stop_client_();

  char addr_buf[MAC_ADDRESS_PRETTY_BUFFER_SIZE];
  ESP_LOGI(TAG, "Remote %s paired", format_address(this->candidate_, addr_buf));
  this->publish_remote_mac_(this->candidate_);
  this->publish_status_("Paired");
}

void YeelightBlePairing::fail_(const char *message) {
  ESP_LOGW(TAG, "Pairing failed: %s", message);
  this->state_ = PairingState::IDLE;
  this->cancel_timeout(TOKEN_ANSWER_TIMEOUT);
  this->cancel_timeout(PAIRING_DEADLINE);
  this->stop_client_();
  this->publish_status_(message);
}

void YeelightBlePairing::stop_client_() {
  this->parent()->set_auto_connect(false);
  if (this->parent()->state() != esp32_ble_tracker::ClientState::IDLE)
    this->parent()->disconnect();
}

void YeelightBlePairing::publish_status_(const char *status) {
  if (this->status_ != nullptr)
    this->status_->publish_state(status);
}

void YeelightBlePairing::publish_remote_mac_(uint64_t address) {
  if (this->remote_mac_ == nullptr)
    return;
  if (address == 0) {
    this->remote_mac_->publish_state("");
    return;
  }
  char buf[MAC_ADDRESS_PRETTY_BUFFER_SIZE];
  this->remote_mac_->publish_state(format_address(address, buf));
}

}  // namespace esphome::yeelight_ble_pairing

#endif  // USE_ESP32
