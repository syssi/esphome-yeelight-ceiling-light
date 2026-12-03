#pragma once

#include "esphome/components/ble_client/ble_client.h"
#include "esphome/components/ble_device_base/ble_device.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include "esphome/components/xiaomi_ble/xiaomi_ble.h"
#include "esphome/core/component.h"
#include "esphome/core/preferences.h"
#include "mi_pairing.h"

#include <vector>

#ifdef USE_ESP32

namespace esphome::yeelight_ble_pairing {

enum class PairingState : uint8_t {
  IDLE,
  SEARCHING,       // waiting for the solicited (pairing) beacon of a remote
  CONNECTING,      // the BLE client connects as soon as the remote advertises again
  INIT_SENT,       // MI_KEY1 written to the auth init characteristic
  NOTIFY_PENDING,  // enabling notifications on the auth characteristic
  TOKEN_SENT,      // encrypted token written, waiting up to 10 s for the remote's answer
  KEY_SENT,        // MI_KEY2 written, the beacon key is read next
  READING_KEY,
};

/// Pairs a Yeelight Bluetooth remote or dimmer on request: reads its beacon key with the Mi "register" handshake
/// of ble_monitor's get_beacon_key.py, stores address and key in flash and hands them to the device component.
///
/// A record in flash takes precedence over mac_address and bindkey from YAML: a paired device replaces the
/// configured one, a forgotten device stays forgotten after a reboot.
class YeelightBlePairing final : public Component,
                                 public ble_client::BLEClientNode,
                                 public ble_device_base::ESPBTDeviceListener {
 public:
  explicit YeelightBlePairing(xiaomi_ble::XiaomiPairableDevice *remote) : remote_(remote) {}
  void setup() override;
  void dump_config() override;

  /// Key of the flash record, derived from the id of this component, so every pairing block keeps its own record.
  void set_preference_key(uint32_t key) { this->preference_key_ = key; }
  void set_pairing_timeout(uint32_t timeout) { this->timeout_ = timeout; }
  SUB_TEXT_SENSOR(status)
  SUB_TEXT_SENSOR(remote_mac)

  /// Listens for a device in pairing mode until it is paired or the timeout expires.
  void start_pairing();
  /// Forgets the device, including one configured in YAML, until a device is paired again.
  void forget();
  bool is_pairing() const { return this->state_ != PairingState::IDLE; }

  bool parse_device(const ble_device_base::ESPBTDevice &device) override;
  void gattc_event_handler(esp_gattc_cb_event_t event, esp_gatt_if_t gattc_if,
                           esp_ble_gattc_cb_param_t *param) override;

 protected:
  /// An address of 0 marks a forgotten device.
  struct StoredRemote {
    uint64_t address;
    uint8_t beacon_key[BEACON_KEY_SIZE];
    uint16_t product_id;  // a record of another device type is ignored
  } __attribute__((packed));

  /// Whether another pairing block uses the same BLE client and is pairing right now.
  bool client_used_by_other_();
  bool find_handles_(esp_gatt_if_t gattc_if);
  void write_(uint16_t handle, const uint8_t *data, uint16_t len);
  void send_key2_();
  void finish_(const uint8_t *beacon_key);
  void fail_(const char *message);
  void stop_client_();
  void publish_status_(const char *status);
  void publish_remote_mac_(uint64_t address);

  xiaomi_ble::XiaomiPairableDevice *remote_;
  ESPPreferenceObject pref_;

  uint32_t preference_key_{0};
  uint32_t timeout_{60000};
  uint64_t candidate_{0};
  uint16_t product_id_{0};
  uint16_t handle_auth_{0};
  uint16_t handle_auth_init_{0};
  uint16_t handle_beacon_key_{0};
  bool fixed_handles_{false};
  uint8_t auth_write_acks_{0};
  uint8_t token_[TOKEN_SIZE]{};
  PairingState state_{PairingState::IDLE};

  /// All pairing blocks, so blocks sharing a BLE client don't pair at the same time.
  static std::vector<YeelightBlePairing *> instances;  // NOLINT(cppcoreguidelines-avoid-non-const-global-variables)
};

}  // namespace esphome::yeelight_ble_pairing

#endif  // USE_ESP32
