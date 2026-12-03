#include "esphome/components/xiaomi_ylkg07yl/xiaomi_ylkg07yl.h"

#include <gtest/gtest.h>

#include <initializer_list>
#include <vector>

namespace esphome::xiaomi_ylkg07yl::testing {

// Least significant byte first, as from_scan_result() takes them
static constexpr uint8_t LEGACY_MAC[6] = {0xBC, 0x7B, 0xC4, 0x41, 0x24, 0xF8};  // F8:24:41:C4:7B:BC
static constexpr uint8_t MODERN_MAC[6] = {0x5C, 0xD3, 0x50, 0x12, 0xC9, 0x70};  // 70:C9:12:50:D3:5C

// MiBeacon V3, frame count 0x53: button pressed once
static const std::vector<uint8_t> LEGACY_PRESS_FRAME = {0x58, 0x30, 0xB6, 0x03, 0x53, 0xBC, 0x7B,
                                                        0xC4, 0x41, 0x24, 0xF8, 0xE2, 0xB6, 0xC4,
                                                        0xD5, 0x01, 0x3A, 0x00, 0x00, 0x00, 0x74};
// MiBeacon V3, frame count 0x56: knob rotated by 13 steps
static const std::vector<uint8_t> LEGACY_ROTATE_FRAME = {0x58, 0x30, 0xB6, 0x03, 0x56, 0xBC, 0x7B,
                                                         0xC4, 0x41, 0x24, 0xF8, 0xA4, 0xAB, 0x1D,
                                                         0x68, 0x0A, 0x05, 0x00, 0x00, 0x00, 0x5E};
// MiBeacon V3, frame count 0x1D: knob rotated by -3 steps
static const std::vector<uint8_t> LEGACY_ROTATE_LEFT_FRAME = {0x58, 0x30, 0xB6, 0x03, 0x1D, 0xBC, 0x7B,
                                                              0xC4, 0x41, 0x24, 0xF8, 0x5E, 0x1F, 0xE1,
                                                              0x5B, 0xAE, 0xE5, 0x00, 0x00, 0x00, 0xBC};
// MiBeacon V3, frame count 0x2A: knob rotated by -1 step while the button is held
static const std::vector<uint8_t> LEGACY_PRESS_AND_ROTATE_LEFT_1_FRAME = {0x58, 0x30, 0xB6, 0x03, 0x2A, 0xBC, 0x7B,
                                                                          0xC4, 0x41, 0x24, 0xF8, 0xA4, 0x09, 0xF8,
                                                                          0x72, 0xB5, 0xF3, 0x00, 0x00, 0x00, 0x9C};
// MiBeacon V3, frame count 0x2B: knob rotated by -5 steps while the button is held
static const std::vector<uint8_t> LEGACY_PRESS_AND_ROTATE_LEFT_5_FRAME = {0x58, 0x30, 0xB6, 0x03, 0x2B, 0xBC, 0x7B,
                                                                          0xC4, 0x41, 0x24, 0xF8, 0xDF, 0x7A, 0x3D,
                                                                          0x33, 0xC5, 0x09, 0x00, 0x00, 0x00, 0x36};
// MiBeacon V3, frame counts 0x32 to 0x34: button held, encoder value counting up from 0 to 2
static const std::vector<uint8_t> LEGACY_LONG_PRESS_0_FRAME = {0x58, 0x30, 0xB6, 0x03, 0x32, 0xBC, 0x7B,
                                                               0xC4, 0x41, 0x24, 0xF8, 0x15, 0xCF, 0x5C,
                                                               0x6C, 0x1C, 0xBF, 0x00, 0x00, 0x00, 0xFD};
static const std::vector<uint8_t> LEGACY_LONG_PRESS_1_FRAME = {0x58, 0x30, 0xB6, 0x03, 0x33, 0xBC, 0x7B,
                                                               0xC4, 0x41, 0x24, 0xF8, 0x7D, 0x46, 0xCD,
                                                               0x05, 0xE3, 0x76, 0x00, 0x00, 0x00, 0x7F};
static const std::vector<uint8_t> LEGACY_LONG_PRESS_2_FRAME = {0x58, 0x30, 0xB6, 0x03, 0x34, 0xBC, 0x7B,
                                                               0xC4, 0x41, 0x24, 0xF8, 0x3D, 0xE1, 0xEA,
                                                               0x82, 0xC1, 0x2C, 0x00, 0x00, 0x00, 0x7C};
// Unencrypted beacon without values, frame count 0x01, sent between the event frames
static const std::vector<uint8_t> LEGACY_BEACON_FRAME = {0x51, 0x32, 0xB6, 0x03, 0x01, 0xBC, 0x7B, 0xC4,
                                                         0x41, 0x24, 0xF8, 0x02, 0x00, 0x02, 0x01, 0x10};
// 12 byte bindkey ef3afd53f5c7853a080a3d52, padded with 0xFF as the code generator does
static constexpr std::initializer_list<uint8_t> LEGACY_BINDKEY = {0xEF, 0x3A, 0xFD, 0x53, 0xF5, 0xC7, 0x85, 0x3A,
                                                                  0x08, 0x0A, 0x3D, 0x52, 0xFF, 0xFF, 0xFF, 0xFF};

// MiBeacon V5 without MAC address, frame count 0x4F: button pressed once
static const std::vector<uint8_t> MODERN_FRAME = {0x48, 0x50, 0xB6, 0x03, 0x4F, 0x9E, 0xD6, 0x8B, 0x74,
                                                  0xBE, 0x06, 0x0B, 0x00, 0x00, 0x62, 0x42, 0x26, 0xBB};
// 12 byte bindkey 5ab9badac3b1becfc5ef5dcd, padded with 0xFF as the code generator does
static constexpr std::initializer_list<uint8_t> MODERN_BINDKEY = {0x5A, 0xB9, 0xBA, 0xDA, 0xC3, 0xB1, 0xBE, 0xCF,
                                                                  0xC5, 0xEF, 0x5D, 0xCD, 0xFF, 0xFF, 0xFF, 0xFF};

struct Events {
  std::vector<int> presses;
  std::vector<int> long_presses;
  std::vector<int> rotations;
  std::vector<int> press_and_rotations;
};

static ble_device_base::ESPBTDevice device_from(const uint8_t *mac, const std::vector<uint8_t> &frame) {
  std::vector<uint8_t> adv = {static_cast<uint8_t>(frame.size() + 3), 0x16, 0x95, 0xFE};
  adv.insert(adv.end(), frame.begin(), frame.end());
  ble_device_base::ESPBTDevice device;
  device.from_scan_result(mac, -60, 0, adv.data(), static_cast<uint16_t>(adv.size()));
  return device;
}

static void setup_dimmer(XiaomiYLKG07YL &dimmer, Events &events, const ble_device_base::ESPBTDevice &device,
                         std::initializer_list<uint8_t> bindkey) {
  dimmer.set_address(device.address_uint64());
  dimmer.set_bindkey(bindkey);
  dimmer.add_on_press_callback([&events](int value) { events.presses.push_back(value); });
  dimmer.add_on_long_press_callback([&events](int value) { events.long_presses.push_back(value); });
  dimmer.add_on_rotate_callback([&events](int value) { events.rotations.push_back(value); });
  dimmer.add_on_press_and_rotate_callback([&events](int value) { events.press_and_rotations.push_back(value); });
}

TEST(XiaomiYLKG07YL, DecryptsLegacyPressFrame) {
  auto device = device_from(LEGACY_MAC, LEGACY_PRESS_FRAME);
  XiaomiYLKG07YL dimmer;
  Events events;
  setup_dimmer(dimmer, events, device, LEGACY_BINDKEY);
  EXPECT_TRUE(dimmer.parse_device(device));
  EXPECT_EQ(events.presses, std::vector<int>{1});
  EXPECT_TRUE(events.long_presses.empty());
  EXPECT_TRUE(events.rotations.empty());
  EXPECT_TRUE(events.press_and_rotations.empty());
  EXPECT_EQ(device.get_service_datas()[0].data, LEGACY_PRESS_FRAME);
}

TEST(XiaomiYLKG07YL, ReportsEachFrameOfLongPress) {
  XiaomiYLKG07YL dimmer;
  Events events;
  setup_dimmer(dimmer, events, device_from(LEGACY_MAC, LEGACY_LONG_PRESS_0_FRAME), LEGACY_BINDKEY);
  for (const auto *frame : {&LEGACY_LONG_PRESS_0_FRAME, &LEGACY_LONG_PRESS_1_FRAME, &LEGACY_LONG_PRESS_2_FRAME})
    EXPECT_TRUE(dimmer.parse_device(device_from(LEGACY_MAC, *frame)));
  EXPECT_EQ(events.long_presses, (std::vector<int>{0, 1, 2}));
  EXPECT_TRUE(events.presses.empty());
  EXPECT_TRUE(events.rotations.empty());
  EXPECT_TRUE(events.press_and_rotations.empty());
}

TEST(XiaomiYLKG07YL, DecryptsLegacyRotateFrame) {
  auto device = device_from(LEGACY_MAC, LEGACY_ROTATE_FRAME);
  XiaomiYLKG07YL dimmer;
  Events events;
  setup_dimmer(dimmer, events, device, LEGACY_BINDKEY);
  EXPECT_TRUE(dimmer.parse_device(device));
  EXPECT_TRUE(events.presses.empty());
  EXPECT_EQ(events.rotations, std::vector<int>{13});
  EXPECT_TRUE(events.press_and_rotations.empty());
}

TEST(XiaomiYLKG07YL, DecryptsModernFrame) {
  auto device = device_from(MODERN_MAC, MODERN_FRAME);
  XiaomiYLKG07YL dimmer;
  Events events;
  setup_dimmer(dimmer, events, device, MODERN_BINDKEY);
  EXPECT_TRUE(dimmer.parse_device(device));
  EXPECT_EQ(events.presses, std::vector<int>{1});
  EXPECT_TRUE(events.rotations.empty());
  EXPECT_EQ(device.get_service_datas()[0].data, MODERN_FRAME);
}

TEST(XiaomiYLKG07YL, RejectsModernFrameWithWrongBindkey) {
  auto device = device_from(MODERN_MAC, MODERN_FRAME);
  XiaomiYLKG07YL dimmer;
  Events events;
  setup_dimmer(dimmer, events, device, LEGACY_BINDKEY);
  EXPECT_FALSE(dimmer.parse_device(device));
}

TEST(XiaomiYLKG07YL, DropsRepeatedFrameCount) {
  auto device = device_from(LEGACY_MAC, LEGACY_PRESS_FRAME);
  XiaomiYLKG07YL dimmer;
  Events events;
  setup_dimmer(dimmer, events, device, LEGACY_BINDKEY);
  EXPECT_TRUE(dimmer.parse_device(device));
  EXPECT_FALSE(dimmer.parse_device(device));
  EXPECT_EQ(events.presses.size(), 1u);
}

TEST(XiaomiYLKG07YL, ReportsSignedPressAndRotateSteps) {
  auto first = device_from(LEGACY_MAC, LEGACY_PRESS_AND_ROTATE_LEFT_1_FRAME);
  auto second = device_from(LEGACY_MAC, LEGACY_PRESS_AND_ROTATE_LEFT_5_FRAME);
  XiaomiYLKG07YL dimmer;
  Events events;
  setup_dimmer(dimmer, events, first, LEGACY_BINDKEY);
  EXPECT_TRUE(dimmer.parse_device(first));
  EXPECT_TRUE(dimmer.parse_device(second));
  EXPECT_TRUE(events.presses.empty());
  EXPECT_TRUE(events.rotations.empty());
  EXPECT_EQ(events.press_and_rotations, (std::vector<int>{-1, -5}));
}

TEST(XiaomiYLKG07YL, BeaconWithoutValuesDoesNotResetDuplicateFilter) {
  auto event = device_from(LEGACY_MAC, LEGACY_ROTATE_LEFT_FRAME);
  auto beacon = device_from(LEGACY_MAC, LEGACY_BEACON_FRAME);
  XiaomiYLKG07YL dimmer;
  Events events;
  setup_dimmer(dimmer, events, event, LEGACY_BINDKEY);
  EXPECT_TRUE(dimmer.parse_device(event));
  EXPECT_FALSE(dimmer.parse_device(beacon));
  EXPECT_FALSE(dimmer.parse_device(event));
  EXPECT_EQ(events.rotations, std::vector<int>{-3});
}

TEST(XiaomiYLKG07YL, LegacyDecryptionRejectsModernVersion) {
  // A V3 frame of the legacy size, relabelled as MiBeacon V5
  auto frame = LEGACY_PRESS_FRAME;
  frame[1] = (frame[1] & 0x0F) | 0x50;
  auto raw = frame;
  EXPECT_FALSE(xiaomi_ble::decrypt_xiaomi_legacy_payload(raw.data(), raw.size(), LEGACY_BINDKEY.begin(),
                                                         device_from(LEGACY_MAC, frame).address_uint64()));
  EXPECT_EQ(raw, frame);
}

TEST(XiaomiYLKG07YL, DropsModernVersionFrameOfLegacySize) {
  auto frame = LEGACY_PRESS_FRAME;
  frame[1] = (frame[1] & 0x0F) | 0x50;
  auto device = device_from(LEGACY_MAC, frame);
  XiaomiYLKG07YL dimmer;
  Events events;
  setup_dimmer(dimmer, events, device, LEGACY_BINDKEY);
  EXPECT_FALSE(dimmer.parse_device(device));
  EXPECT_TRUE(events.presses.empty());
  EXPECT_TRUE(events.rotations.empty());
  EXPECT_TRUE(events.press_and_rotations.empty());
}

TEST(XiaomiYLKG07YL, PairedDimmerDecryptsModernFrameWithBeaconKey) {
  // The 12 byte beacon key read during pairing; set_remote() pads it like the code generator
  static constexpr uint8_t BEACON_KEY[12] = {0x5A, 0xB9, 0xBA, 0xDA, 0xC3, 0xB1, 0xBE, 0xCF, 0xC5, 0xEF, 0x5D, 0xCD};
  auto device = device_from(MODERN_MAC, MODERN_FRAME);
  XiaomiYLKG07YL dimmer;
  Events events;
  dimmer.add_on_press_callback([&events](int value) { events.presses.push_back(value); });
  dimmer.set_remote(device.address_uint64(), BEACON_KEY);
  EXPECT_TRUE(dimmer.parse_device(device));
  EXPECT_EQ(events.presses, std::vector<int>{1});
}

TEST(XiaomiYLKG07YL, SupportsPairingOfDimmerProduct) {
  XiaomiYLKG07YL dimmer;
  EXPECT_TRUE(dimmer.supports_product_id(0x03B6));
  EXPECT_FALSE(dimmer.supports_product_id(0x0153));
}

}  // namespace esphome::xiaomi_ylkg07yl::testing
