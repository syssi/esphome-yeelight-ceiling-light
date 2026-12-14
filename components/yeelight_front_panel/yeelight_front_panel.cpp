#include "yeelight_front_panel.h"

#include "esphome/core/log.h"

#include <algorithm>
#include <cinttypes>
#include <cmath>
#include <cstring>

// Fallback for ESPHome < 2026.10.0
#ifndef ESPHOME_LOG_TAG
#define ESPHOME_LOG_TAG(name, tag) static const char *const name = tag
#endif

namespace esphome::yeelight_front_panel {

ESPHOME_LOG_TAG(TAG, "yeelight_front_panel");

void IRAM_ATTR HOT FrontPanelTriggerStore::gpio_intr(FrontPanelTriggerStore *store) {
  // Plain assignment: increment of a volatile object is deprecated in C++20. Only the ISR writes it.
  store->event_count = store->event_count + 1;
}

void YeelightFrontPanel::setup() {
  this->trigger_pin_->setup();
  this->trigger_pin_->attach_interrupt(FrontPanelTriggerStore::gpio_intr, &this->store_, gpio::INTERRUPT_FALLING_EDGE);
  ESP_LOGD(TAG, "Trigger pin level after setup: %d", this->trigger_pin_->digital_read());

  if (this->debug_) {
    // A trigger line stuck low, or a wrong pin that never moves, shows up here
    // even when no interrupt ever fires.
    this->set_interval("health", 10000, [this]() {
      ESP_LOGD(TAG, "Health: trigger level=%d, interrupts=%" PRIu32 ", handled=%" PRIu32 ", leds=0x%04X%s",
               this->trigger_pin_->digital_read(), this->store_.event_count, this->last_event_count_, this->led_state_,
               this->leds_dirty_ ? LOG_STR_LITERAL(" (pending)") : LOG_STR_LITERAL(""));
    });
  }
}

void YeelightFrontPanel::dump_config() {
  ESP_LOGCONFIG(TAG, "Yeelight front panel:");
  ESP_LOGCONFIG(TAG, "  Slider: %u LEDs, %u levels", SLIDER_LEDS, SLIDER_LEVELS);
  LOG_I2C_DEVICE(this);
  LOG_PIN("  Trigger pin: ", this->trigger_pin_);
}

void YeelightFrontPanel::loop() {
  const uint32_t event_count = this->store_.event_count;
  if (event_count != this->last_event_count_) {
    // Several edges per loop are normal (a held button repeats) and lose
    // nothing: every read returns the whole panel state.
    const uint32_t coalesced = event_count - this->last_event_count_ - 1;
    if (coalesced > 0) {
      ESP_LOGD(TAG, "Coalesced %" PRIu32 " additional trigger interrupt(s)", coalesced);
    }
    ESP_LOGD(TAG, "Trigger interrupt #%" PRIu32 ", line now %d", event_count, this->trigger_pin_->digital_read());
    this->last_event_count_ = event_count;
    this->read_event_();
    this->last_read_ms_ = millis();
    this->last_trigger_level_ = false;
  } else {
    const bool level = this->trigger_pin_->digital_read();
    if (!level && millis() - this->last_read_ms_ >= 50) {
      // The falling edge alone loses events: the panel was seen holding the
      // line low indefinitely after a burst of touches. Keep reading until released.
      ESP_LOGV(TAG, "Trigger line still low, polling");
      this->read_event_();
      this->last_read_ms_ = millis();
    } else if (level && !this->last_trigger_level_) {
      // The panel can release the line before its final state has been read -
      // a button release went missing that way. One more read picks it up.
      ESP_LOGD(TAG, "Trigger line released, reading final state");
      this->read_event_();
      this->last_read_ms_ = millis();
    }
    this->last_trigger_level_ = level;
  }

  if (this->leds_dirty_ && (!this->led_write_failed_ || millis() - this->last_led_write_ms_ >= LED_RETRY_INTERVAL_MS)) {
    this->flush_leds_();
  }
}

void YeelightFrontPanel::read_event_() {
  char hex[format_hex_pretty_size(EVENT_LENGTH)];

  // No request message is needed; a plain read returns the panel state.
  uint8_t message[EVENT_LENGTH];
  const i2c::ErrorCode err = this->read(message, EVENT_LENGTH);
  if (err != i2c::ERROR_OK) {
    ESP_LOGW(TAG, "Reading the pending event failed (i2c error %d)", err);
    return;
  }

  FrontPanelEvent event;
  if (!this->parse_event_(message, &event)) {
    ESP_LOGW(TAG, "Unrecognised message: %s", format_hex_pretty_to(hex, message, EVENT_LENGTH, '.'));
    return;
  }

  // While the trigger line is held low the panel is polled, and answers with an
  // idle message once nothing is pending. Those would drown everything else in the log.
  if (event.part == FrontPanelPart::UNKNOWN) {
    ESP_LOGV(TAG, "Idle message: %s", format_hex_pretty_to(hex, message, EVENT_LENGTH, '.'));
  } else {
    if (this->debug_) {
      ESP_LOGI(TAG, "Message: %s", format_hex_pretty_to(hex, message, EVENT_LENGTH, '.'));
    }
    ESP_LOGD(TAG, "Event: part=%u action=%u level=%u", static_cast<uint8_t>(event.part),
             static_cast<uint8_t>(event.action), event.slider_level);
  }

  this->event_callback_.call(event);
}

bool YeelightFrontPanel::parse_event_(const uint8_t *message, FrontPanelEvent *event) {
  if (message[0] != 0x0A || message[4] >= SLIDER_LEVELS)
    return false;

  // Byte 5 has only been seen as 00 so far; it may report both buttons touched
  // at once. Until that is known, a change is logged and otherwise ignored.
  if (message[5] != this->last_message_[5]) {
    ESP_LOGI(TAG, "Byte 5 changed to 0x%02X (power 0x%02X, color 0x%02X)", message[5], message[1], message[2]);
  }

  // The panel reports its whole state on every read and never clears stale
  // fields: after a button press the slider still shows its last state and
  // position. Only a field that changed since the previous message is an event.
  // Where several changed, the original touch_event_handler's precedence
  // applies: color button over power button over slider.
  //
  // A button can also drop from touch or held straight to 00 without the 03
  // ever being read (seen when the panel released the trigger line early).
  // That drop counts as the release.
  const auto button_changed = [this, message](uint8_t i) {
    if (message[i] == this->last_message_[i])
      return false;
    return message[i] != 0x00 || this->last_message_[i] == 0x01 || this->last_message_[i] == 0x02;
  };
  const bool color = button_changed(2);
  const bool power = button_changed(1);
  const bool slider =
      (message[3] != this->last_message_[3] || message[4] != this->last_message_[4]) && message[3] != 0x00;
  std::memcpy(this->last_message_, message, EVENT_LENGTH);

  if (color || power) {
    event->part = color ? FrontPanelPart::COLOR_BUTTON : FrontPanelPart::POWER_BUTTON;
    switch (color ? message[2] : message[1]) {
      case 0x01:
        event->action = FrontPanelAction::TOUCH;
        return true;
      case 0x02:
        // Held. Sent once on the change, then repeated unchanged.
        event->action = FrontPanelAction::UNKNOWN;
        return true;
      case 0x00:
      case 0x03:
        event->action = FrontPanelAction::RELEASE;
        return true;
      default:
        return false;
    }
  }

  if (slider) {
    event->part = FrontPanelPart::SLIDER;
    // 01 on touch and while moving, 02 on release.
    switch (message[3]) {
      case 0x01:
        event->action = FrontPanelAction::TOUCH;
        break;
      case 0x02:
        event->action = FrontPanelAction::RELEASE;
        break;
      default:
        return false;
    }
    // Position 0 is the "-" end, next to the power button - already level 1.
    // The position sent with a release is not where the finger left: captures
    // show 06, 0B or 0C regardless. Only touches carry a level.
    if (event->action == FrontPanelAction::TOUCH)
      event->slider_level = message[4] + 1;
    return true;
  }

  // Nothing changed: a repeat, or the idle answer while the line is still low.
  return true;
}

void YeelightFrontPanel::flush_leds_() {
  const uint8_t message[LED_MESSAGE_LENGTH] = {LED_COMMAND, static_cast<uint8_t>(this->led_state_ & 0xFF),
                                               static_cast<uint8_t>(this->led_state_ >> 8)};
  char hex[format_hex_pretty_size(LED_MESSAGE_LENGTH)];
  ESP_LOGD(TAG, "LED update 0x%04X: %s", this->led_state_, format_hex_pretty_to(hex, message, LED_MESSAGE_LENGTH, '.'));
  const i2c::ErrorCode err = this->write(message, LED_MESSAGE_LENGTH);
  this->last_led_write_ms_ = millis();
  // A failed write stays pending and is retried from loop(), throttled to
  // LED_RETRY_INTERVAL_MS. A later state change is picked up by that retry.
  this->led_write_failed_ = err != i2c::ERROR_OK;
  this->leds_dirty_ = this->led_write_failed_;
  if (this->led_write_failed_) {
    ESP_LOGW(TAG, "Updating the front panel LEDs failed (i2c error %d), retrying", err);
  }
}

void YeelightFrontPanel::set_slider_level(float level) {
  if (!(level > 0.0f)) {
    this->turn_off_leds(LED_ALL_SLIDER);
    return;
  }

  // At least one LED stays lit for any level above zero.
  const uint8_t lit_count = std::max<uint8_t>(1, static_cast<uint8_t>(std::ceil(std::min(level, 1.0f) * SLIDER_LEDS)));
  const uint16_t slider_leds = static_cast<uint16_t>((1u << lit_count) - 1u);

  this->set_leds((this->led_state_ & ~LED_ALL_SLIDER) | slider_leds);
}

}  // namespace esphome::yeelight_front_panel
