#pragma once

#include "esphome/components/ble_device_base/ble_device.h"
#include "esphome/core/optional.h"

#include <initializer_list>

namespace esphome::xiaomi_ble {

struct XiaomiParseResult {
  enum {
    TYPE_HHCCJCY01,
    TYPE_GCLS002,
    TYPE_HHCCPOT002,
    TYPE_LYWSDCGQ,
    TYPE_LYWSD02,
    TYPE_LYWSD02MMC,
    TYPE_CGG1,
    TYPE_LYWSD03MMC,
    TYPE_XMWSDJ04MMC,
    TYPE_CGD1,
    TYPE_CGDK2,
    TYPE_JQJCY01YM,
    TYPE_MUE4094RT,
    TYPE_WX08ZM,
    TYPE_MJYD02YLA,
    TYPE_MHOC303,
    TYPE_MHOC401,
    TYPE_CGPR1,
    TYPE_RTCGQ02LM,
    TYPE_YLYK01YL,
    TYPE_YLYK01YL_FANCL,
    TYPE_YLKG07YL,
  } type;
  const char *name;
  optional<float> temperature;
  optional<float> humidity;
  optional<float> moisture;
  optional<float> conductivity;
  optional<float> illuminance;
  optional<float> formaldehyde;
  optional<float> battery_level;
  optional<float> tablet;
  optional<float> idle_time;
  optional<bool> is_active;
  optional<bool> has_motion;
  optional<bool> is_light;
  optional<bool> button_press;
  optional<uint8_t> keycode;
  optional<uint8_t> encoder_value;
  optional<uint8_t> action_type;
  bool has_encryption;  // 0x08
  int raw_offset;
};

struct XiaomiAESVector {
  uint8_t key[16];
  uint8_t plaintext[16];
  uint8_t ciphertext[16];
  uint8_t authdata[16];
  uint8_t iv[16];
  uint8_t tag[16];
  size_t keysize;
  size_t authsize;
  size_t datasize;
  size_t tagsize;
  size_t ivsize;
};

/// Largest MiBeacon frame decrypt_xiaomi_payload() accepts.
static constexpr size_t XIAOMI_MAX_ENCRYPTED_FRAME_SIZE = 24;

bool parse_xiaomi_value(uint16_t value_type, const uint8_t *data, uint8_t value_length, XiaomiParseResult &result);
bool parse_xiaomi_message(const uint8_t *message, size_t size, XiaomiParseResult &result);
/// Parses the frame control and product id; the caller checks the 0xFE95 UUID and filters duplicates.
optional<XiaomiParseResult> parse_xiaomi_header(const uint8_t *raw, size_t size);
/// Decrypts the payload of `raw` in place and clears its encryption flag.
bool decrypt_xiaomi_payload(uint8_t *raw, size_t size, const uint8_t *bindkey, uint64_t address);
/// Highest MiBeacon version that uses the V2/V3 encryption of decrypt_xiaomi_legacy_payload().
static constexpr uint8_t XIAOMI_MAX_LEGACY_VERSION = 3;
/// MiBeacon version from the upper nibble of the frame control; `raw` must hold at least 2 bytes.
inline uint8_t get_xiaomi_version(const uint8_t *raw) { return raw[1] >> 4; }
/// Decrypts a MiBeacon V2/V3 payload of `raw` with a 12 byte `bindkey` in place and clears its encryption flag.
/// These frames carry no message integrity code, so a wrong bindkey is not detected.
/// Frames of a later MiBeacon version are rejected.
bool decrypt_xiaomi_legacy_payload(uint8_t *raw, size_t size, const uint8_t *bindkey, uint64_t address);

/// A Xiaomi MiBeacon device: matches its address, decodes each frame once and hands it to publish_result().
class XiaomiDevice : public ble_device_base::ESPBTDeviceListener {
 public:
  void set_address(uint64_t address) { this->address_ = address; }
  bool parse_device(const ble_device_base::ESPBTDevice &device) override {
    return this->parse_xiaomi_device_(device, nullptr);
  }

 protected:
  /// Encrypted frames are dropped when `bindkey` is null.
  bool parse_xiaomi_device_(const ble_device_base::ESPBTDevice &device, const uint8_t *bindkey);
  /// Decrypts `raw` in place; devices with another encryption scheme override this.
  virtual bool decrypt_payload(uint8_t *raw, size_t size, const uint8_t *bindkey) {
    return decrypt_xiaomi_payload(raw, size, bindkey, this->address_);
  }
  virtual void publish_result(const XiaomiParseResult &result) = 0;

  uint64_t address_{0};
  optional<uint8_t> last_frame_count_;
};

/// A XiaomiDevice whose frames are encrypted with a bindkey.
class XiaomiEncryptedDevice : public XiaomiDevice {
 public:
  void set_bindkey(std::initializer_list<uint8_t> bindkey);
  bool parse_device(const ble_device_base::ESPBTDevice &device) override;
  /// Switches to another device at runtime: its address and 12 byte beacon key (nullptr for a device
  /// without encryption). The key is padded with 0xFF like the code generator does, so MiBeacon V4/V5
  /// frames decrypt as well. An address of 0 forgets the device.
  void set_remote(uint64_t address, const uint8_t *beacon_key);
  uint64_t get_address() const { return this->address_; }

 protected:
  bool has_bindkey_() const;
  void dump_bindkey_(const char *tag) const;

  uint8_t bindkey_[16]{};
  bool warned_missing_bindkey_{false};
};

/// A XiaomiEncryptedDevice that yeelight_ble_pairing can pair at runtime.
class XiaomiPairableDevice : public XiaomiEncryptedDevice {
 public:
  /// Whether a pairing beacon with this MiBeacon product id comes from a device of this type.
  virtual bool supports_product_id(uint16_t product_id) const = 0;
  /// Tells the user how to put the device into pairing mode.
  virtual const char *pairing_hint() const = 0;
};

class XiaomiListener final : public ble_device_base::ESPBTDeviceListener {
 public:
  bool parse_device(const ble_device_base::ESPBTDevice &device) override;
};

}  // namespace esphome::xiaomi_ble
