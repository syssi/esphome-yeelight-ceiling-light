#pragma once

#include "esphome/components/sensor/sensor.h"
#include "esphome/components/xiaomi_ble/xiaomi_ble.h"
#include "esphome/core/automation.h"
#include "esphome/core/component.h"

namespace esphome::xiaomi_ylkg07yl {

static const uint8_t KEYCODE_BUTTON = 0;
static const uint8_t KEYCODE_LONG_PRESS = 1;

static const uint8_t ACTION_TYPE_PRESS = 3;
static const uint8_t ACTION_TYPE_ROTATE = 4;

/// YLKG07YL and YLKG08YL
static constexpr uint16_t PRODUCT_ID_YLKG07YL = 0x03B6;

class XiaomiYLKG07YL final : public Component, public xiaomi_ble::XiaomiEncryptedDevice {
 public:
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::DATA; }
  void set_keycode_sensor(sensor::Sensor *keycode_sensor) { keycode_sensor_ = keycode_sensor; }
  void set_encoder_value_sensor(sensor::Sensor *encoder_value_sensor) { encoder_value_sensor_ = encoder_value_sensor; }
  void set_action_type_sensor(sensor::Sensor *action_type_sensor) { action_type_sensor_ = action_type_sensor; }
  void add_on_press_callback(std::function<void(int)> &&callback) { this->press_callback_.add(std::move(callback)); }
  void add_on_long_press_callback(std::function<void(int)> &&callback) {
    this->long_press_callback_.add(std::move(callback));
  }
  void add_on_rotate_callback(std::function<void(int)> &&callback) { this->rotate_callback_.add(std::move(callback)); }
  void add_on_press_and_rotate_callback(std::function<void(int)> &&callback) {
    this->press_and_rotate_callback_.add(std::move(callback));
  }
  bool supports_product_id(uint16_t product_id) const override { return product_id == PRODUCT_ID_YLKG07YL; }
  // Holding the knob only sends long press frames; the dimmer does not accept connections then
  const char *pairing_hint() const override {
    return "Press the pairing button on the top of the dimmer housing, not the knob";
  }

 protected:
  bool decrypt_payload(uint8_t *raw, size_t size, const uint8_t *bindkey) override;
  void publish_result(const xiaomi_ble::XiaomiParseResult &res) override;

  sensor::Sensor *keycode_sensor_{nullptr};
  sensor::Sensor *encoder_value_sensor_{nullptr};
  sensor::Sensor *action_type_sensor_{nullptr};
  CallbackManager<void(int)> press_callback_{};
  CallbackManager<void(int)> long_press_callback_{};
  CallbackManager<void(int)> rotate_callback_{};
  CallbackManager<void(int)> press_and_rotate_callback_{};
};

}  // namespace esphome::xiaomi_ylkg07yl
