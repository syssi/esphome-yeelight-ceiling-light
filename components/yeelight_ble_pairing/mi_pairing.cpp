#include "mi_pairing.h"

#include <cstring>
#include <utility>

namespace esphome::yeelight_ble_pairing {

static constexpr uint8_t MI_KEY2[MI_KEY_SIZE] = {0x92, 0xAB, 0x54, 0xFA};
static constexpr uint16_t FRAME_CONTROL_SOLICITED = 0x0200;  // the device asks to be bound (pairing mode)
static constexpr size_t MIX_SIZE = 8;

void rc4(const uint8_t *key, size_t key_len, const uint8_t *in, size_t len, uint8_t *out) {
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

static void mix_a(uint64_t a, uint16_t product_id, uint8_t *out) {
  const uint8_t pid_lo = product_id & 0xFF;
  const uint8_t mix[MIX_SIZE] = {mac_byte(a, 0), mac_byte(a, 2), mac_byte(a, 5), pid_lo,
                                 pid_lo,         mac_byte(a, 4), mac_byte(a, 5), mac_byte(a, 1)};
  memcpy(out, mix, MIX_SIZE);
}

static void mix_b(uint64_t a, uint16_t product_id, uint8_t *out) {
  const uint8_t pid_lo = product_id & 0xFF;
  const uint8_t pid_hi = product_id >> 8;
  const uint8_t mix[MIX_SIZE] = {mac_byte(a, 0), mac_byte(a, 2), mac_byte(a, 5), pid_hi,
                                 mac_byte(a, 4), mac_byte(a, 0), mac_byte(a, 5), pid_lo};
  memcpy(out, mix, MIX_SIZE);
}

bool parse_pairing_beacon(const uint8_t *data, size_t len, uint16_t *product_id) {
  if (len < 5)
    return false;
  const uint16_t frame_control = data[0] | (data[1] << 8);
  if ((frame_control & FRAME_CONTROL_SOLICITED) == 0)
    return false;
  *product_id = data[2] | (data[3] << 8);
  return true;
}

void encrypt_token(uint64_t address, uint16_t product_id, const uint8_t *token, uint8_t *out) {
  uint8_t key[MIX_SIZE];
  mix_a(address, product_id, key);
  rc4(key, sizeof(key), token, TOKEN_SIZE, out);
}

bool token_answer_matches(uint64_t address, uint16_t product_id, const uint8_t *token, const uint8_t *answer) {
  uint8_t key_a[MIX_SIZE], key_b[MIX_SIZE];
  mix_a(address, product_id, key_a);
  mix_b(address, product_id, key_b);
  uint8_t tmp[TOKEN_SIZE], check[TOKEN_SIZE];
  rc4(key_a, sizeof(key_a), answer, TOKEN_SIZE, tmp);
  rc4(key_b, sizeof(key_b), tmp, TOKEN_SIZE, check);
  return memcmp(check, token, TOKEN_SIZE) == 0;
}

void encrypt_key2(const uint8_t *token, uint8_t *out) { rc4(token, TOKEN_SIZE, MI_KEY2, MI_KEY_SIZE, out); }

void decrypt_beacon_key(const uint8_t *token, const uint8_t *encrypted, uint8_t *beacon_key) {
  rc4(token, TOKEN_SIZE, encrypted, BEACON_KEY_SIZE, beacon_key);
}

RemoteSource choose_remote(bool record_loaded, uint64_t stored_address, bool product_supported) {
  if (!record_loaded)
    return RemoteSource::YAML;
  if (stored_address == 0)
    return RemoteSource::FORGOTTEN;
  return product_supported ? RemoteSource::STORED : RemoteSource::OTHER_PRODUCT;
}

}  // namespace esphome::yeelight_ble_pairing
