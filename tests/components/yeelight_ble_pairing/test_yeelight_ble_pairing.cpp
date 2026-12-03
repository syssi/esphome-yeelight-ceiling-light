#include "esphome/components/yeelight_ble_pairing/mi_pairing.h"

#include <gtest/gtest.h>

#include <array>
#include <vector>

namespace esphome::yeelight_ble_pairing::testing {

// The expected values were computed independently of this implementation for the same MAC address, product id
// and token.
static constexpr uint64_t REMOTE_ADDRESS = 0xA4C1386C232D;  // A4:C1:38:6C:23:2D
static constexpr uint16_t REMOTE_PRODUCT_ID = 0x0153;
static constexpr uint64_t DIMMER_ADDRESS = 0xF82441C47BBC;  // F8:24:41:C4:7B:BC
static constexpr uint16_t DIMMER_PRODUCT_ID = 0x03B6;
static constexpr uint8_t TOKEN[TOKEN_SIZE] = {0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B};

using Token = std::array<uint8_t, TOKEN_SIZE>;

TEST(MiPairingRc4, MatchesTheKnownTestVector) {
  static constexpr uint8_t KEY[] = {'K', 'e', 'y'};
  static constexpr uint8_t PLAINTEXT[] = {'P', 'l', 'a', 'i', 'n', 't', 'e', 'x', 't'};
  std::array<uint8_t, sizeof(PLAINTEXT)> out{};
  rc4(KEY, sizeof(KEY), PLAINTEXT, sizeof(PLAINTEXT), out.data());
  EXPECT_EQ(out, (std::array<uint8_t, 9>{0xBB, 0xF3, 0x16, 0xE8, 0xD9, 0x40, 0xAF, 0x0A, 0xD3}));
}

TEST(MiPairingRc4, DecryptsWhatItEncrypted) {
  Token encrypted{}, decrypted{};
  rc4(TOKEN, sizeof(TOKEN), TOKEN, sizeof(TOKEN), encrypted.data());
  rc4(TOKEN, sizeof(TOKEN), encrypted.data(), encrypted.size(), decrypted.data());
  EXPECT_EQ(decrypted, (Token{0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B}));
}

TEST(MiPairingBeacon, SolicitedFrameOfTheRemoteIsAPairingBeacon) {
  // Frame control 0x3250: the plain frame control 0x3050 of the remote with the solicited bit set
  const std::vector<uint8_t> frame{0x50, 0x32, 0x53, 0x01, 0x07};
  uint16_t product_id = 0;
  EXPECT_TRUE(parse_pairing_beacon(frame.data(), frame.size(), &product_id));
  EXPECT_EQ(product_id, REMOTE_PRODUCT_ID);
}

TEST(MiPairingBeacon, EncryptedSolicitedFrameIsAPairingBeacon) {
  const std::vector<uint8_t> frame{0x58, 0x32, 0xB6, 0x03, 0x07};
  uint16_t product_id = 0;
  EXPECT_TRUE(parse_pairing_beacon(frame.data(), frame.size(), &product_id));
  EXPECT_EQ(product_id, DIMMER_PRODUCT_ID);
}

TEST(MiPairingBeacon, ButtonFrameIsNoPairingBeacon) {
  // A key press of a remote that is not in pairing mode
  const std::vector<uint8_t> frame{0x50, 0x30, 0x53, 0x01, 0x07};
  uint16_t product_id = 0;
  EXPECT_FALSE(parse_pairing_beacon(frame.data(), frame.size(), &product_id));
}

TEST(MiPairingBeacon, TooShortFrameIsNoPairingBeacon) {
  const std::vector<uint8_t> frame{0x50, 0x32, 0x53, 0x01};
  uint16_t product_id = 0;
  EXPECT_FALSE(parse_pairing_beacon(frame.data(), frame.size(), &product_id));
}

TEST(MiPairingHandshake, EncryptsTheTokenLikeGetBeaconKey) {
  Token encrypted{};
  encrypt_token(REMOTE_ADDRESS, REMOTE_PRODUCT_ID, TOKEN, encrypted.data());
  EXPECT_EQ(encrypted, (Token{0x70, 0x9C, 0xF5, 0x6F, 0xD1, 0x44, 0x5D, 0x3C, 0xC1, 0x0A, 0x3B, 0x80}));

  encrypt_token(DIMMER_ADDRESS, DIMMER_PRODUCT_ID, TOKEN, encrypted.data());
  EXPECT_EQ(encrypted, (Token{0x02, 0x81, 0x1C, 0xFD, 0xF7, 0x84, 0x77, 0xBA, 0x44, 0x86, 0xD5, 0x94}));
}

TEST(MiPairingHandshake, AcceptsTheAnswerOfTheDevice) {
  // The answer of the device: the token encrypted with mixB and then with mixA
  static constexpr uint8_t REMOTE_ANSWER[TOKEN_SIZE] = {0xC4, 0xAB, 0xF1, 0x2B, 0x5A, 0x47,
                                                        0xED, 0xCC, 0x90, 0xA9, 0x5E, 0x64};
  static constexpr uint8_t DIMMER_ANSWER[TOKEN_SIZE] = {0x4C, 0x6E, 0x5C, 0x84, 0xCD, 0xF7,
                                                        0xE7, 0xE4, 0xCB, 0x14, 0x50, 0xE4};
  EXPECT_TRUE(token_answer_matches(REMOTE_ADDRESS, REMOTE_PRODUCT_ID, TOKEN, REMOTE_ANSWER));
  EXPECT_TRUE(token_answer_matches(DIMMER_ADDRESS, DIMMER_PRODUCT_ID, TOKEN, DIMMER_ANSWER));
}

TEST(MiPairingHandshake, RejectsAnAnswerForAnotherDevice) {
  static constexpr uint8_t REMOTE_ANSWER[TOKEN_SIZE] = {0xC4, 0xAB, 0xF1, 0x2B, 0x5A, 0x47,
                                                        0xED, 0xCC, 0x90, 0xA9, 0x5E, 0x64};
  EXPECT_FALSE(token_answer_matches(DIMMER_ADDRESS, DIMMER_PRODUCT_ID, TOKEN, REMOTE_ANSWER));
  EXPECT_FALSE(token_answer_matches(REMOTE_ADDRESS, DIMMER_PRODUCT_ID, TOKEN, REMOTE_ANSWER));
}

TEST(MiPairingHandshake, RejectsAModifiedAnswer) {
  uint8_t answer[TOKEN_SIZE] = {0xC4, 0xAB, 0xF1, 0x2B, 0x5A, 0x47, 0xED, 0xCC, 0x90, 0xA9, 0x5E, 0x64};
  answer[TOKEN_SIZE - 1] ^= 0x01;
  EXPECT_FALSE(token_answer_matches(REMOTE_ADDRESS, REMOTE_PRODUCT_ID, TOKEN, answer));
}

TEST(MiPairingHandshake, EncryptsKey2WithTheToken) {
  std::array<uint8_t, MI_KEY_SIZE> key2{};
  encrypt_key2(TOKEN, key2.data());
  EXPECT_EQ(key2, (std::array<uint8_t, MI_KEY_SIZE>{0xB1, 0x10, 0x15, 0x79}));
}

TEST(MiPairingHandshake, DecryptsTheBeaconKey) {
  static constexpr uint8_t ENCRYPTED_KEY[BEACON_KEY_SIZE] = {0x3C, 0x95, 0x7C, 0xCF, 0x5C, 0x97,
                                                             0x3C, 0x31, 0x9E, 0x33, 0x0C, 0x24};
  std::array<uint8_t, BEACON_KEY_SIZE> beacon_key{};
  decrypt_beacon_key(TOKEN, ENCRYPTED_KEY, beacon_key.data());
  EXPECT_EQ(beacon_key, (std::array<uint8_t, BEACON_KEY_SIZE>{0x1F, 0x2E, 0x3D, 0x4C, 0x5B, 0x6A, 0x79, 0x88, 0x97,
                                                              0xA6, 0xB5, 0xC4}));
}

TEST(MiPairingBoot, WithoutRecordTheDeviceFromYamlIsUsed) {
  EXPECT_EQ(choose_remote(false, 0, false), RemoteSource::YAML);
}

TEST(MiPairingBoot, PairedDeviceTakesPrecedenceOverYaml) {
  EXPECT_EQ(choose_remote(true, REMOTE_ADDRESS, true), RemoteSource::STORED);
}

TEST(MiPairingBoot, ForgottenDeviceStaysForgotten) {
  // forget() stores an empty record, whose product id 0 no device supports
  EXPECT_EQ(choose_remote(true, 0, false), RemoteSource::FORGOTTEN);
}

TEST(MiPairingBoot, RecordOfAnotherDeviceTypeIsIgnored) {
  // For example after pointing remote_id at the dimmer
  EXPECT_EQ(choose_remote(true, REMOTE_ADDRESS, false), RemoteSource::OTHER_PRODUCT);
}

}  // namespace esphome::yeelight_ble_pairing::testing
