#include "xiaomi_ylkg07yl.h"
#include "esphome/core/log.h"

namespace esphome::xiaomi_ylkg07yl {

ESPHOME_LOG_TAG(TAG, "xiaomi_ylkg07yl");

void XiaomiYLKG07YL::dump_config() {
  ESP_LOGCONFIG(TAG, "Xiaomi YLKG07YL");
  if (this->address_ == 0) {
    ESP_LOGW(TAG, "  No MAC address, pair the dimmer");
  }
  this->dump_bindkey_(TAG);
  LOG_SENSOR("  ", "Keycode", this->keycode_sensor_);
  LOG_SENSOR("  ", "Encoder value", this->encoder_value_sensor_);
  LOG_SENSOR("  ", "Action type", this->action_type_sensor_);
}

bool XiaomiYLKG07YL::decrypt_payload(uint8_t *raw, size_t size, const uint8_t *bindkey) {
  // Older firmware sends MiBeacon V2/V3 frames encrypted with the 12 byte bindkey,
  // newer firmware MiBeacon V4/V5 frames encrypted with the padded 16 byte bindkey.
  // V2/V3 frames carry no message integrity code, so the scheme follows the version, never a decryption attempt.
  if (xiaomi_ble::get_xiaomi_version(raw) <= xiaomi_ble::XIAOMI_MAX_LEGACY_VERSION)
    return xiaomi_ble::decrypt_xiaomi_legacy_payload(raw, size, bindkey, this->address_);
  return xiaomi_ble::decrypt_xiaomi_payload(raw, size, bindkey, this->address_);
}

void XiaomiYLKG07YL::publish_result(const xiaomi_ble::XiaomiParseResult &res) {
  if (!res.keycode.has_value())
    return;

  // The encoder value is a signed rotation step count
  optional<int> encoder_value;
  if (res.encoder_value.has_value())
    encoder_value = static_cast<int8_t>(*res.encoder_value);

  if (this->keycode_sensor_ != nullptr)
    this->keycode_sensor_->publish_state(*res.keycode);

  if (this->encoder_value_sensor_ != nullptr && encoder_value.has_value())
    this->encoder_value_sensor_->publish_state(*encoder_value);

  if (this->action_type_sensor_ != nullptr && res.action_type.has_value())
    this->action_type_sensor_->publish_state(*res.action_type);

  if (encoder_value.has_value() && res.action_type.has_value()) {
    if (*res.action_type == ACTION_TYPE_PRESS && *res.keycode == KEYCODE_BUTTON)
      this->press_callback_.call(*encoder_value);
    // While the button is held, a frame follows about every 0.4 s; its encoder value counts up from 0
    if (*res.action_type == ACTION_TYPE_PRESS && *res.keycode == KEYCODE_LONG_PRESS)
      this->long_press_callback_.call(*encoder_value);
    if (*res.action_type == ACTION_TYPE_ROTATE && *res.keycode == KEYCODE_BUTTON)
      this->rotate_callback_.call(*encoder_value);
    // While the button is held, the keycode carries the signed rotation step count
    if (*res.action_type == ACTION_TYPE_ROTATE && *res.keycode != KEYCODE_BUTTON)
      this->press_and_rotate_callback_.call(static_cast<int8_t>(*res.keycode));
  }
}

}  // namespace esphome::xiaomi_ylkg07yl
