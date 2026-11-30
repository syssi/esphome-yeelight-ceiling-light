#include "xiaomi_ylyk01yl.h"
#include "esphome/core/log.h"

#include <cstring>

namespace esphome::xiaomi_ylyk01yl {

ESPHOME_LOG_TAG(TAG, "xiaomi_ylyk01yl");

void XiaomiYLYK01YL::dump_config() {
  ESP_LOGCONFIG(TAG, "Xiaomi YLYK01YL");
  if (this->has_bindkey_()) {
    this->dump_bindkey_(TAG);
  } else {
    ESP_LOGCONFIG(TAG, "  Bindkey: not set");
  }
  LOG_SENSOR("  ", "Keycode", this->keycode_);
}

bool XiaomiYLYK01YL::decrypt_payload(uint8_t *raw, size_t size, const uint8_t *bindkey) {
  // Some remotes broadcast plain frames, others MiBeacon V2/V3 frames encrypted with the 12 byte beacon key,
  // and newer ones possibly MiBeacon V4/V5 frames encrypted with the padded 16 byte bindkey.
  // V2/V3 frames carry no message integrity code, so the scheme follows the version, never a decryption attempt.
  if (xiaomi_ble::get_xiaomi_version(raw) <= xiaomi_ble::XIAOMI_MAX_LEGACY_VERSION)
    return xiaomi_ble::decrypt_xiaomi_legacy_payload(raw, size, bindkey, this->address_);
  return xiaomi_ble::decrypt_xiaomi_payload(raw, size, bindkey, this->address_);
}

bool XiaomiYLYK01YL::has_bindkey_() const {
  for (uint8_t byte : this->bindkey_) {
    if (byte != 0)
      return true;
  }
  return false;
}

bool XiaomiYLYK01YL::parse_device(const ble_device_base::ESPBTDevice &device) {
  if (this->has_bindkey_())
    return this->parse_xiaomi_device_(device, this->bindkey_);

  // Without a bindkey encrypted frames are dropped. Tell the user once instead of failing silently.
  if (!this->warned_missing_bindkey_ && device.address_uint64() == this->address_) {
    for (const auto &service_data : device.get_service_datas()) {
      if (service_data.uuid.contains(0x95, 0xFE) && !service_data.data.empty() && (service_data.data[0] & 0x08)) {
        ESP_LOGW(TAG, "The remote sends encrypted frames, please configure its bindkey (beacon key)");
        this->warned_missing_bindkey_ = true;
        break;
      }
    }
  }
  return this->parse_xiaomi_device_(device, nullptr);
}

void XiaomiYLYK01YL::set_remote(uint64_t address, const uint8_t *beacon_key) {
  this->address_ = address;
  memset(this->bindkey_, 0, sizeof(this->bindkey_));
  if (beacon_key != nullptr) {
    // Padded with 0xFF like the code generator does, so V4/V5 frames decrypt as well
    memcpy(this->bindkey_, beacon_key, 12);
    memset(this->bindkey_ + 12, 0xFF, sizeof(this->bindkey_) - 12);
  }
  this->last_frame_count_.reset();
  this->warned_missing_bindkey_ = false;
}

void XiaomiYLYK01YL::publish_result(const xiaomi_ble::XiaomiParseResult &res) {
  if (!res.keycode.has_value())
    return;

  if (this->keycode_ != nullptr)
    this->keycode_->publish_state(*res.keycode);

  if (res.action_type.has_value())
    this->receive_callback_.call(*res.keycode, *res.action_type == ACTION_TYPE_LONG_PRESS);
}

void XiaomiYLYK01YL::add_on_receive_callback(std::function<void(uint8_t, bool)> &&callback) {
  this->receive_callback_.add(std::move(callback));
}

}  // namespace esphome::xiaomi_ylyk01yl
