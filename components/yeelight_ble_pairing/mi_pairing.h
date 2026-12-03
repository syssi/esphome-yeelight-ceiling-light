#pragma once

#include <cstddef>
#include <cstdint>

/// The Mi "register" handshake, which reads the beacon key of a Xiaomi BLE device, and the boot decision of
/// yeelight_ble_pairing, without any Bluetooth access, so they run in the host unit tests as well.
namespace esphome::yeelight_ble_pairing {

static constexpr size_t TOKEN_SIZE = 12;
static constexpr size_t BEACON_KEY_SIZE = 12;
static constexpr size_t MI_KEY_SIZE = 4;

/// Written to the auth init characteristic to start the handshake
static constexpr uint8_t MI_KEY1[MI_KEY_SIZE] = {0x90, 0xCA, 0x85, 0xDE};

/// RC4, the cipher of the handshake
void rc4(const uint8_t *key, size_t key_len, const uint8_t *in, size_t len, uint8_t *out);

/// Byte i of the MAC address, least significant first (the byte order the handshake uses)
inline uint8_t mac_byte(uint64_t address, int i) { return static_cast<uint8_t>(address >> (8 * i)); }

/// Reads the plain header of MiBeacon service data (UUID FE95): true and the product id if the device asks to be
/// bound (pairing mode). The encryption bit does not matter.
bool parse_pairing_beacon(const uint8_t *data, size_t len, uint16_t *product_id);

/// The token as written to the auth characteristic, encrypted with mixA of address and product id
void encrypt_token(uint64_t address, uint16_t product_id, const uint8_t *token, uint8_t *out);
/// Whether the device's answer to the token decrypts with mixA and then mixB to the token
bool token_answer_matches(uint64_t address, uint16_t product_id, const uint8_t *token, const uint8_t *answer);
/// MI_KEY2 encrypted with the token, written to the auth characteristic after the answer
void encrypt_key2(const uint8_t *token, uint8_t *out);
/// The beacon key from the value of the beacon key characteristic
void decrypt_beacon_key(const uint8_t *token, const uint8_t *encrypted, uint8_t *beacon_key);

enum class RemoteSource : uint8_t {
  YAML,           // no flash record: mac_address and bindkey from YAML, if any
  OTHER_PRODUCT,  // the record belongs to another type of device, so YAML is used
  STORED,         // the paired device from the flash record
  FORGOTTEN,      // the device was forgotten, no device is used until another one is paired
};

/// Which device to use at boot. A flash record takes precedence over YAML, unless it belongs to another type of
/// device.
RemoteSource choose_remote(bool record_loaded, uint64_t stored_address, bool product_supported);

}  // namespace esphome::yeelight_ble_pairing
