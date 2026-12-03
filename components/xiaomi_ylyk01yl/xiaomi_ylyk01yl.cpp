#include "xiaomi_ylyk01yl.h"
#include "esphome/core/log.h"

namespace esphome::xiaomi_ylyk01yl {

ESPHOME_LOG_TAG(TAG, "xiaomi_ylyk01yl");

void XiaomiYLYK01YL::dump_config() {
  ESP_LOGCONFIG(TAG, "Xiaomi YLYK01YL");
  if (this->address_ == 0) {
    ESP_LOGW(TAG, "  No MAC address, pair the remote");
  }
  this->dump_bindkey_(TAG);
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
