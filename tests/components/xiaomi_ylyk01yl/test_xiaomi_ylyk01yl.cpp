#include "esphome/components/xiaomi_ylyk01yl/xiaomi_ylyk01yl.h"

#include <gtest/gtest.h>

#include <initializer_list>
#include <utility>
#include <vector>

namespace esphome::xiaomi_ylyk01yl::testing {

// Least significant byte first, as from_scan_result() takes them
static constexpr uint8_t MAC[6] = {0x2D, 0x23, 0x6C, 0x38, 0xC1, 0xA4};  // A4:C1:38:6C:23:2D

static std::vector<uint8_t> frame(uint16_t product_id, uint8_t frame_count, uint8_t keycode, uint8_t action_type) {
  return {0x50,
          0x30,
          static_cast<uint8_t>(product_id & 0xFF),
          static_cast<uint8_t>(product_id >> 8),
          frame_count,
          MAC[0],
          MAC[1],
          MAC[2],
          MAC[3],
          MAC[4],
          MAC[5],
          0x01,
          0x10,
          0x03,
          keycode,
          0x00,
          action_type};
}

// MiBeacon V3, frame count 0x10: "+" pressed. Encrypted with the 12 byte beacon key 1f2e3d4c5b6a798897a6b5c4.
// Bytes 11 to 16 are the ciphertext, 17 to 19 the extended frame count; the last byte is not verified.
static const std::vector<uint8_t> ENCRYPTED_PRESS_FRAME = {0x58, 0x30, 0x53, 0x01, 0x10, 0x2D, 0x23,
                                                           0x6C, 0x38, 0xC1, 0xA4, 0xC6, 0x58, 0xF8,
                                                           0x8D, 0x87, 0x6E, 0x00, 0x00, 0x00, 0x00};
// MiBeacon V3, frame count 0x11: "-" held, same beacon key
static const std::vector<uint8_t> ENCRYPTED_LONG_PRESS_FRAME = {0x58, 0x30, 0x53, 0x01, 0x11, 0x2D, 0x23,
                                                                0x6C, 0x38, 0xC1, 0xA4, 0x1D, 0xBE, 0x28,
                                                                0xB0, 0xC3, 0x96, 0x00, 0x00, 0x00, 0x00};
// MiBeacon V5 without MAC address, frame count 0x12: "+" pressed, same beacon key
static const std::vector<uint8_t> ENCRYPTED_V5_PRESS_FRAME = {0x48, 0x50, 0x53, 0x01, 0x12, 0x3B, 0x90, 0xD5, 0x97,
                                                              0x23, 0x58, 0x01, 0x00, 0x00, 0xC5, 0x5E, 0x63, 0x7A};
// MiBeacon V5 without MAC address, frame count 0x13: "-" held, same beacon key
static const std::vector<uint8_t> ENCRYPTED_V5_LONG_PRESS_FRAME = {
    0x48, 0x50, 0x53, 0x01, 0x13, 0x34, 0xF1, 0x22, 0x6D, 0xBC, 0x42, 0x01, 0x00, 0x00, 0x4A, 0x92, 0x7A, 0x6D};
// Plain frame with MAC address and capability byte: "+" pressed. It is as long as the V5 frames without MAC address.
static const std::vector<uint8_t> CAPABILITY_PRESS_FRAME = {0x70, 0x30, 0x53, 0x01, 0x14, 0x2D, 0x23, 0x6C, 0x38,
                                                            0xC1, 0xA4, 0x08, 0x01, 0x10, 0x03, 0x03, 0x00, 0x00};
// 12 byte beacon key, padded with 0xFF as the code generator does
static constexpr std::initializer_list<uint8_t> BINDKEY = {0x1F, 0x2E, 0x3D, 0x4C, 0x5B, 0x6A, 0x79, 0x88,
                                                           0x97, 0xA6, 0xB5, 0xC4, 0xFF, 0xFF, 0xFF, 0xFF};
static constexpr std::initializer_list<uint8_t> WRONG_BINDKEY = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
                                                                 0x88, 0x99, 0xAA, 0xBB, 0xFF, 0xFF, 0xFF, 0xFF};

static ble_device_base::ESPBTDevice device_from(const std::vector<uint8_t> &frame) {
  std::vector<uint8_t> adv = {static_cast<uint8_t>(frame.size() + 3), 0x16, 0x95, 0xFE};
  adv.insert(adv.end(), frame.begin(), frame.end());
  ble_device_base::ESPBTDevice device;
  device.from_scan_result(MAC, -60, 0, adv.data(), static_cast<uint16_t>(adv.size()));
  return device;
}

class XiaomiYLYK01YLTest : public ::testing::Test {
 protected:
  void SetUp() override {
    this->remote_.set_address(device_from(frame(0x0153, 0, 0, 0)).address_uint64());
    this->remote_.add_on_receive_callback(
        [this](uint8_t keycode, bool is_long_press) { this->events_.emplace_back(keycode, is_long_press); });
  }

  XiaomiYLYK01YL remote_;
  std::vector<std::pair<uint8_t, bool>> events_;
};

TEST_F(XiaomiYLYK01YLTest, ReportsPress) {
  EXPECT_TRUE(this->remote_.parse_device(device_from(frame(0x0153, 1, 3, 0))));
  ASSERT_EQ(this->events_.size(), 1u);
  EXPECT_EQ(this->events_[0], std::make_pair(uint8_t{3}, false));
}

TEST_F(XiaomiYLYK01YLTest, ReportsLongPress) {
  EXPECT_TRUE(this->remote_.parse_device(device_from(frame(0x0153, 1, 5, 2))));
  ASSERT_EQ(this->events_.size(), 1u);
  EXPECT_EQ(this->events_[0], std::make_pair(uint8_t{5}, true));
}

TEST_F(XiaomiYLYK01YLTest, ReportsCeilingFanRemote) {
  EXPECT_TRUE(this->remote_.parse_device(device_from(frame(0x068E, 1, 4, 0))));
  ASSERT_EQ(this->events_.size(), 1u);
  EXPECT_EQ(this->events_[0], std::make_pair(uint8_t{4}, false));
}

TEST_F(XiaomiYLYK01YLTest, ReportsFirstFrame) {
  EXPECT_TRUE(this->remote_.parse_device(device_from(frame(0x0153, 0, 1, 0))));
  EXPECT_EQ(this->events_.size(), 1u);
}

TEST_F(XiaomiYLYK01YLTest, DropsRepeatedFrameCount) {
  auto device = device_from(frame(0x0153, 7, 0, 0));
  EXPECT_TRUE(this->remote_.parse_device(device));
  EXPECT_FALSE(this->remote_.parse_device(device));
  EXPECT_EQ(this->events_.size(), 1u);
}

TEST_F(XiaomiYLYK01YLTest, IgnoresUnknownProduct) {
  EXPECT_FALSE(this->remote_.parse_device(device_from(frame(0x1234, 1, 0, 0))));
  EXPECT_TRUE(this->events_.empty());
}

TEST_F(XiaomiYLYK01YLTest, DecryptsLegacyPress) {
  this->remote_.set_bindkey(BINDKEY);
  EXPECT_TRUE(this->remote_.parse_device(device_from(ENCRYPTED_PRESS_FRAME)));
  ASSERT_EQ(this->events_.size(), 1u);
  EXPECT_EQ(this->events_[0], std::make_pair(uint8_t{3}, false));
}

TEST_F(XiaomiYLYK01YLTest, DecryptsLegacyLongPress) {
  this->remote_.set_bindkey(BINDKEY);
  EXPECT_TRUE(this->remote_.parse_device(device_from(ENCRYPTED_LONG_PRESS_FRAME)));
  ASSERT_EQ(this->events_.size(), 1u);
  EXPECT_EQ(this->events_[0], std::make_pair(uint8_t{5}, true));
}

TEST_F(XiaomiYLYK01YLTest, DecryptsPressWithoutMacAddress) {
  this->remote_.set_bindkey(BINDKEY);
  EXPECT_TRUE(this->remote_.parse_device(device_from(ENCRYPTED_V5_PRESS_FRAME)));
  ASSERT_EQ(this->events_.size(), 1u);
  EXPECT_EQ(this->events_[0], std::make_pair(uint8_t{3}, false));
}

TEST_F(XiaomiYLYK01YLTest, DecryptsLongPressWithoutMacAddress) {
  this->remote_.set_bindkey(BINDKEY);
  EXPECT_TRUE(this->remote_.parse_device(device_from(ENCRYPTED_V5_LONG_PRESS_FRAME)));
  ASSERT_EQ(this->events_.size(), 1u);
  EXPECT_EQ(this->events_[0], std::make_pair(uint8_t{5}, true));
}

TEST_F(XiaomiYLYK01YLTest, DropsFrameWithoutMacAddressWithWrongBindkey) {
  this->remote_.set_bindkey(WRONG_BINDKEY);
  EXPECT_FALSE(this->remote_.parse_device(device_from(ENCRYPTED_V5_PRESS_FRAME)));
  EXPECT_TRUE(this->events_.empty());
}

TEST_F(XiaomiYLYK01YLTest, ReportsPressWithCapabilityByte) {
  EXPECT_TRUE(this->remote_.parse_device(device_from(CAPABILITY_PRESS_FRAME)));
  ASSERT_EQ(this->events_.size(), 1u);
  EXPECT_EQ(this->events_[0], std::make_pair(uint8_t{3}, false));
}

TEST_F(XiaomiYLYK01YLTest, DropsEncryptedFrameWithoutBindkey) {
  EXPECT_FALSE(this->remote_.parse_device(device_from(ENCRYPTED_PRESS_FRAME)));
  EXPECT_TRUE(this->events_.empty());
}

TEST_F(XiaomiYLYK01YLTest, DropsEncryptedFrameWithWrongBindkey) {
  this->remote_.set_bindkey(WRONG_BINDKEY);
  EXPECT_FALSE(this->remote_.parse_device(device_from(ENCRYPTED_PRESS_FRAME)));
  EXPECT_TRUE(this->events_.empty());
}

TEST_F(XiaomiYLYK01YLTest, PlainFramesNeedNoBindkey) {
  this->remote_.set_bindkey(BINDKEY);
  EXPECT_TRUE(this->remote_.parse_device(device_from(frame(0x0153, 1, 0, 0))));
  EXPECT_EQ(this->events_.size(), 1u);
}

TEST_F(XiaomiYLYK01YLTest, PairedRemoteDecryptsWithBeaconKey) {
  static constexpr uint8_t BEACON_KEY[12] = {0x1F, 0x2E, 0x3D, 0x4C, 0x5B, 0x6A, 0x79, 0x88, 0x97, 0xA6, 0xB5, 0xC4};
  const uint64_t address = this->remote_.get_address();
  this->remote_.set_remote(0, nullptr);
  this->remote_.set_remote(address, BEACON_KEY);
  EXPECT_EQ(this->remote_.get_address(), address);
  EXPECT_TRUE(this->remote_.parse_device(device_from(ENCRYPTED_PRESS_FRAME)));
  ASSERT_EQ(this->events_.size(), 1u);
  EXPECT_EQ(this->events_[0], std::make_pair(uint8_t{3}, false));
}

TEST_F(XiaomiYLYK01YLTest, ForgottenRemoteIsIgnored) {
  this->remote_.set_bindkey(BINDKEY);
  this->remote_.set_remote(0, nullptr);
  EXPECT_FALSE(this->remote_.parse_device(device_from(frame(0x0153, 1, 0, 0))));
  EXPECT_FALSE(this->remote_.parse_device(device_from(ENCRYPTED_PRESS_FRAME)));
  EXPECT_TRUE(this->events_.empty());
}

TEST_F(XiaomiYLYK01YLTest, SetRemoteResetsDuplicateFilter) {
  auto device = device_from(frame(0x0153, 7, 0, 0));
  EXPECT_TRUE(this->remote_.parse_device(device));
  this->remote_.set_remote(this->remote_.get_address(), nullptr);
  EXPECT_TRUE(this->remote_.parse_device(device));
  EXPECT_EQ(this->events_.size(), 2u);
}

TEST_F(XiaomiYLYK01YLTest, SupportsPairingOfRemoteProducts) {
  EXPECT_TRUE(this->remote_.supports_product_id(0x0153));
  EXPECT_TRUE(this->remote_.supports_product_id(0x068E));
  EXPECT_FALSE(this->remote_.supports_product_id(0x03B6));
}

}  // namespace esphome::xiaomi_ylyk01yl::testing
