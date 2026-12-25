# esphome-yeelight-ceiling-light

![GitHub actions](https://github.com/syssi/esphome-yeelight-ceiling-light/actions/workflows/ci.yaml/badge.svg)
![GitHub stars](https://img.shields.io/github/stars/syssi/esphome-yeelight-ceiling-light)
![GitHub forks](https://img.shields.io/github/forks/syssi/esphome-yeelight-ceiling-light)
![GitHub watchers](https://img.shields.io/github/watchers/syssi/esphome-yeelight-ceiling-light)
[!["Buy Me A Coffee"](https://img.shields.io/badge/buy%20me%20a%20coffee-donate-yellow.svg)](https://www.buymeacoffee.com/syssi)

ESPHome custom firmware for ESP32 based Yeelight Ceiling Lights.

## Requirements

* [ESPHome 2026.1.0 or higher](https://github.com/esphome/esphome/releases). The Bluetooth remotes YLYK01YL and YLKG07YL require ESPHome 2026.11.0 or higher.
* TTL-to-USB module (FTDI/CH430/PL2303) and some wires to flash the device once

## Installation

```bash
# Install esphome
pip3 install esphome

# Clone this external component
git clone https://github.com/syssi/esphome-yeelight-ceiling-light.git
cd esphome-yeelight-ceiling-light

# Create a secrets.yaml containing some setup specific secrets
cat > secrets.yaml <<EOF
wifi_ssid: MY_WIFI_SSID
wifi_password: MY_WIFI_PASSWORD

# Required for the configurations with a Bluetooth remote YLYK01YL or dimmer YLKG07YL only.
# Use the MAC address and the 12 byte beacon key (bindkey) of your remote / dimmer.
# The bindkeys are commented out in the examples: pairing by the "Pair remote" /
# "Pair dimmer" button is the preferred way and stores the key in flash.
remote0_mac_address: MY_REMOTE_MAC_ADDRESS
remote0_bindkey: MY_REMOTE_BINDKEY
dimmer0_mac_address: MY_DIMMER_MAC_ADDRESS
dimmer0_bindkey: MY_DIMMER_BINDKEY
EOF

# Validate the configuration, create a binary, upload it, and start logs
esphome run yeelink_light_ceiling15.yaml
```

## Supported devices

| Name                                             | Model                     | Model no.   | Specs                                   |
| ------------------------------------------------ | ------------------------- | ----------- | --------------------------------------- |
| Yeelight Ceiling Light YLXD76YL                  | yeelink.light.ceil26      | YLXD76YL    | AC220V, 23W, 1500lm, 2700K-6500K, 32cm  |
| Yeelight XianYu C2001C550                        | yeelink.light.ceil26      | C2001C550   | AC220V, 50W, 2700K-6500K, 55.5cm        |
| Yeelight XianYu C2001C450                        | yeelink.light.ceil26      | C2001C450   | AC220V, 50W, 2700K-6500K, 45.5cm        |
| Yeelight XianYu C2001S500 (untested!)            | yeelink.light.ceil26(?)   | C2001S500   | AC220V, 50W, 2700K-6500K, 50.5x50.5cm   |
| Yeelight 1S YLDD05Y Lightstrip                   | yeelink.light.strip6      | YLDD05Y     | AC220V, 50W, RGB                        |
| Yeelight Meteorite Ceiling Light                 | yeelink.light.ceiling10   | YLDL01YL    | AC220V, 33W, 2700K-6500K, 7W RGB ambient light, 90x7x4 cm  |
| Yeelight Ceiling Light YLXD42YL                  | yeelink.light.ceiling15   | YLXD42YL    | AC220V, 32W, 2200lm, 2700K-6500K, 48cm  |
| Yeelight Ceiling Light YLXD41YL                  | yeelink.light.ceiling11   | YLXD41YL    | AC220V, 28W, 1800lm, 2700K-6500K, 32cm  |
| Yeelight Haoshi LED Ceiling Light Plus (square)  | yeelink.light.ceiling8    | YLXD10YL    | AC220V, 45W, square                     |
| Yeelight Staria Bedside LED                      | yeelink.light.lamp9       | YLCT02YL    | AC220V, 20W, 350lm, 2700K-6500K, without charger |
| Yeelight Staria Pro Bedside LED                  | yeelink.light.lamp9       | YLCT03YL    | AC220V, 20W, 350lm, 2700K-6500K, Qi charger      |
| Yeelight Staria LED Floor Lamp                   | yeelink.light.lamp10      | YLLD01YL    | RGB, 2700K-6500K, I2C front panel with slider |
| Mi Smart LED Ceiling Light                       | yeelink.light.ceiling22   | MJXDD001 / MJXDD01SYL     | AC220V, 45W, 3100lm, 2700K-6000K, 45cm    |
| Yeelight Ceiling Light YLXD50YL                  | yeelink.light.ceiling20   | YLXD50YL    | AC220V, 50W, 3100lm, 2700K-6500K, RGB ambient light, 47cm  |
| Yeelight Arwen 450C                              | yeelink.light.ceilc       | YLXD013-B   | AC220V, 50W, 4000lm, 2700K-6500K, RGB ambient light, 50cm  |
| Yeelight Arwen 450S                              | yeelink.light.ceilc       | YLXD013     | AC220V, 50W, 3000lm, 2700K-6500K, RGB ambient light, 45cm  |
| [Yeelight Arwen 550C](https://github.com/syssi/esphome-yeelight-ceiling-light/issues/22)  | yeelink.light.ceilc       | YLXD013-C   | AC220V, 50W, 4500lm, 2700K-6500K, RGB ambient light, 60cm  |
| [Yeelight Arwen 550S](https://github.com/syssi/esphome-yeelight-ceiling-light/issues/22)  | yeelink.light.ceilb       | YLXD013-A   | AC220V, 50W, 3500lm, 2700K-6500K, RGB ambient light, 55cm  |
| [Yeelight Arwen D500](https://github.com/syssi/esphome-yeelight-ceiling-light/issues/125)  | yeelink.light.ceil43(?)   | YLXDD-0149  | AC220V, RGB front light, RGB ambient light  |
| [Yeelight Arwen D600](https://github.com/syssi/esphome-yeelight-ceiling-light/issues/125)  | yeelink.light.ceil43      | YLXDD-0150  | AC220V, 50W, 4800lm, 2700K-6500K, RGB front light, RGB ambient light, 60cm  |
| Yeelight Arwen A2001 450                         | yeelink.light.ceil29      | YLXD032     | AC220V, 50W, 4500lm, 2700K-6500K, 50cm  |
| Yeelight Arwen A2001 550                         | yeelink.light.ceil29      | YLXD031     | AC220V, 50W, 4800lm, 2700K-6500K, 60cm  |
| [Yeelight Ceiling Light A2001R900](#ylpw13yl)    | yeelink.light.ceila       | YLPW13YL    | AC220V, 95W, 6000lm, 2700K-6500K, 93x63 cm  |
| Yeelight Ceiling Light 235C                      | yeelink.light.ceilb       | YLXDD-0030  | AC220V, 18W, 1200lm, 2700K-6500K, RGB ambient light |
| Yeelight Ceiling Light 300C                      | yeelink.light.ceilb       | YLXDD-0033  | AC220V, 21W, 1600lm, 2700K-6500K, RGB ambient light |
| Yeelight Ceiling Light 400C                      | yeelink.light.ceilb       | YLXDD-0034  | AC220V, 24W, 2000lm, 2700K-6500K, RGB ambient light |
| Yeelight Jiaoyue 260 Ceiling Light               | yeelink.light.ceiling24   | YLXD62YI    | AC220V, 10W, 670LM, 2700K-6500K, 26cm |
| [Yeelight Jupiter D C400](https://github.com/syssi/esphome-yeelight-ceiling-light/issues/119)  | yeelink.light.ceil49      | YLXDD027x   | AC220V, 2700K-6500K, RGB ambient light (10 segments), 39cm  |
| Yeelight Jupiter D C500 (untested!)              | yeelink.light.ceil49      | YLXDD027x   | AC220V, 2700K-6500K, RGB ambient light (15 segments)  |
| [Yeelight Jupiter D C600](https://github.com/syssi/esphome-yeelight-ceiling-light/issues/119)  | yeelink.light.ceil49      | YLXDD0273   | AC220V, 2700K-6500K, RGB ambient light (20 segments), 58.5cm  |
| [Yilai Aiyue 480 Ceiling Light](https://github.com/syssi/esphome-yeelight-ceiling-light/issues/88) (untested!)  | yilai.light.ceiling1      | YIXD05YI    | AC220-240V, 32W, 2700K-6500K, 48cm  |

### Flashing over UART

The per-model pinouts below say which pads to use. For what goes wrong once they
are wired - grounding, powering the board, download mode, and reading esptool's
misleading errors - see
[docs/flashing-over-uart.md](docs/flashing-over-uart.md).

### Flashing without opening the device

Every procedure in this repository flashes over UART. On ESP32 models running
stock firmware there is a network-only route: the device's own `miIO.ota`
mechanism, relayed through the Xiaomi cloud, pointed at a file on your LAN.
See [docs/flashing-over-the-network.md](docs/flashing-over-the-network.md) and
the helpers in [`tools/`](tools).

Confirmed on `yeelink.light.lamp9` firmware 2.1.7_0031,
`yeelink.light.ceiling10` firmware 2.0.6_0049, `yeelink.light.ceilc`
(Arwen 550C) firmware 2.0.6_0005 and `yeelink.light.ceilb` firmware
2.1.7_0011. A Yeelight LED Ceiling Light Pro 4 reporting `yeelink.light.ceila`
was also converted from stock firmware 2.1.7_0011. The requirements differ
between the two firmware generations.
It writes only the application partition, so it cannot rescue a device that
will not boot - that still needs UART.

### More ESPHome + Yeelight projects

- [Yeelight LED Screen Light Bar (YLTD001)](https://github.com/dckiller51/esphome-yeelight-led-screen-light-bar)
- [Yeelight Ceiling Light YLXD41YL](https://github.com/jaddel/ESPHome-Configurations/tree/master/Devices/Ceiling%20Yeelight%20YLXD41YL)
- [Xiaomi Mi Desk Lamp 1S (ESP32 based)](https://www.reddit.com/r/Esphome/comments/j11ayw/working_configuration_for_xiaomi_mi_desk_lamp_1s/)
- [Xiaomi Mi Desk Lamp (MJTD01YL, ESP8266 based)](https://github.com/syssi/esphome-mi-desk-lamp)
- [Xiaomi Philips Light](https://github.com/syssi/esphome-xiaomi-philips-light)
- [Xiaomi Mijia Bedside Lamp 2](https://github.com/mmakaay/esphome-xiaomi_bslamp2)
- [How to flash a Yeelight 1S YLDD05Y Lightstrip](https://wouterdev.nl/yeelight-led-strip-1s-flash-esphome/)


## Features

### yeelink.light.ceil26, yeelink.light.ceiling22, yeelink.light.ceila

- Light (CCWW)
  - Brightness
  - Color temperature (2700K-6500K)
- Nightlight (2700K)
  - Brightness
- Sensor
  - Power supply voltage (ESP32 VCC)

### yeelink.light.ceiling10, yeelink.light.ceiling20, yeelink.light.ceilb, yeelink.light.ceilc

- Light (CCWW)
  - Brightness
  - Color temperature (2700K-6500K)
- Nightlight (2700K)
  - Brightness
- Ambient light (RGB)
  - Brightness
  - Color
- Sensor
  - ADC1
  - ADC2

### yeelink.light.ceil29

- Light (CCWW)
  - Brightness
  - Color temperature (2700K-6500K)
- Nightlight (2700K)
  - Brightness
- Sensor
  - ADC1
  - ADC2

### yeelink.light.ceil43

- Light (CCWW)
  - Brightness
  - Color temperature (2700K-6500K)
- Nightlight (untested)
  - Brightness
- Ambient light (RGB)
  - Brightness
  - Color
- Front light (RGB, 9 segments, untested)
  - Brightness
  - Color
  - Addressable effects

The front light is a chain of 9 SM16825E drivers (5 channels, 16 bit, 800 kbit/s) on
GPIO13, driven by the `sm16825` component of this repository.

### yeelink.light.ceil49

- Light (CCWW)
  - Brightness
  - Color temperature (2700K-6500K)
- Ambient light (RGB, 10/15/20 segments)
  - Brightness
  - Color
  - Addressable effects
- Sensor
  - Mains frequency
- Flex switch (toggle the light by a short off/on of the wall switch)

Set the `num_leds` substitution to the size of the lamp: C400 = 10, C500 = 15,
C600 = 20.

### yeelink.light.ceiling15, yeelink.light.ceiling11

- Light (CCWW)
  - Brightness
  - Color temperature (2700K-6500K)
- Nightlight (2700K)
  - Brightness
- Sensor
  - ADC1
  - ADC2

### yeelink.light.ceiling8

- Light (CCWW)
  - Brightness
  - Color temperature (2700K-6500K)
- Nightlight
  - Brightness

### yeelink.light.lamp9, yeelink.light.lampX

- Power button
- Light (CCWW)
  - Brightness
  - Color temperature (2700K-6500K)
- Nightlight (2700K)
  - Brightness

The Staria **Pro** (YLCT03YL) additionally has a Qi charger and its status LED.
See [`yeelink_light_lamp9_pro.yaml`](yeelink_light_lamp9_pro.yaml) and
[the hardware notes](docs/yeelink-light-lamp9-staria-pro.md): the white channels
need a PWM floor to dim without dropping out, and GPIO33 only *enables* the
status LED rather than driving it.

### yeelink.light.lamp10

- Light (RGBWW)
  - Brightness
  - Color
  - Color temperature (2700K-6500K)
- Front panel
  - Power button
  - Color button
  - Touch slider (22 levels)

See [`yeelink_light_lamp10.yaml`](yeelink_light_lamp10.yaml). The front panel is
an I2C device and needs the `yeelight_front_panel` component; its protocol is
documented in [docs/yeelight-front-panel.md](docs/yeelight-front-panel.md). The
LEDs need a PWM floor of about 7% to light.

### yeelink.light.strip6

- Light strip (RGB)
  - Brightness
  - Color

### yeelink.light.ceiling24

- Light (CCWW)
  - Brightness
  - Color temperature (2700K-6500K)
- Sensor
  - ADC1
  - ADC2

### yilai.light.ceiling1

- Light (CCWW)
  - Brightness
  - Color temperature (2700K-6500K)


## Bluetooth remote YLYK01YL and dimmer YLKG07YL

Remotes broadcasting plain frames only need their MAC address (`remote0_mac_address` in `secrets.yaml`), see `yeerc_ylyk01yl.yaml`. Remotes sending encrypted frames need their 12 byte beacon key as `bindkey` (`remote0_bindkey` in `secrets.yaml`) too.

Instead of configuring address and key, the lamp can pair the remote (`xiaomi_ylyk01yl`) or the dimmer (`xiaomi_ylkg07yl`) itself. `mac_address` and `bindkey` are optional then:

```yaml
ble_client:
  - id: pairing_client
    mac_address: "00:00:00:00:00:00"
    auto_connect: false

xiaomi_ylyk01yl:
  id: remote
  on_press:
    - keycode: 0
      then:
        - light.turn_on: ceiling_light

yeelight_ble_pairing:
  id: remote_pairing
  ble_client_id: pairing_client
  remote_id: remote
  timeout: 60s
  status:
    name: "Remote pairing status"
  remote_mac:
    name: "Remote MAC"

button:
  - platform: template
    name: "Pair remote"
    on_press:
      - lambda: id(remote_pairing).start_pairing();
  - platform: template
    name: "Forget remote"
    entity_category: config
    on_press:
      - lambda: id(remote_pairing).forget();
```

Press "Pair remote" and hold OFF + M on the remote until its LED blinks. The lamp listens for a remote in pairing mode only after the button press, so other lamps in range keep their remotes. Pairing the dimmer works the same way: press its pairing button on the top of the housing, not the knob. Holding the knob only sends long press events, and the dimmer does not accept connections then.

Address and beacon key are stored in flash, one record per `yeelight_ble_pairing` id, which is why the block needs an explicit `id`. The record takes precedence over `mac_address` and `bindkey` from YAML: a paired device replaces the configured one, and after "Forget remote" no device is used, also after a reboot, until another one is paired. Changing the `id` of the pairing block starts with a fresh record and the YAML values again. A record of another device type, for example after pointing `remote_id` at the dimmer, is ignored.

With ESP-IDF 5.5.6 and later the GATT service discovery of these remotes fails (status 129). Pairing then uses the fixed handles of `get_beacon_key.py`, and the BLE client logs a harmless warning about `esp_ble_gattc_get_descr_by_char_handle`, because it cannot find the notification descriptor without a discovered service. The pairing component enables notifications itself.

Several pairing blocks can share one `ble_client`, like the remote and the dimmer in the examples. Only one of them pairs at a time: while one is pairing, the others report "BLE client busy".

## Known bugs

Bootloop when BLE Tracker configured. Luckily ESPHome goes into safe mode after 10 unsuccessful boot attempts by default. So the device can be flashed OTA nevertheless.

<details>
  <summary>Bootlog</summary>

```
[11:59:23]ets Jun  8 2016 00:22:57
[11:59:23]
[11:59:23]rst:0xc (SW_CPU_RESET),boot:0x13 (SPI_FAST_FLASH_BOOT)
[11:59:23]configsip: 0, SPIWP:0xee
[11:59:23]clk_drv:0x00,q_drv:0x00,d_drv:0x00,cs0_drv:0x00,hd_drv:0x00,wp_drv:0x00
[11:59:23]mode:DIO, clock div:2
[11:59:23]load:0x3fff0018,len:4
[11:59:23]load:0x3fff001c,len:1044
[11:59:23]load:0x40078000,len:8896
[11:59:23]load:0x40080400,len:5828
[11:59:23]entry 0x400806ac
[11:59:23][I][logger:166]: Log initialized
[11:59:23][C][ota:366]: There have been 8 suspected unsuccessful boot attempts.
[11:59:23][I][app:029]: Running through setup()...
[11:59:23][C][power_supply:010]: Setting up Power Supply...
[11:59:23][C][light:097]: Setting up light 'unused_yeelight night light'...
[11:59:23][D][light:265]: 'unused_yeelight night light' Setting:
[11:59:23][D][light:278]:   Brightness: 100%
[11:59:23][C][light:097]: Setting up light 'unused_yeelight ceiling light'...
[11:59:23][D][light:265]: 'unused_yeelight ceiling light' Setting:
[11:59:23][D][light:278]:   Brightness: 100%
[11:59:23][D][light:282]:   Color Temperature: 1.0 mireds
[11:59:23][D][light:287]:   Red=100%, Green=100%, Blue=100%
[11:59:24][D][esp32_ble_tracker:148]: Starting scan...
[11:59:24][D][binary_sensor:034]: 'unused_yeelight Status': Sending initial state OFF
[11:59:24][C][adc:018]: Setting up ADC 'unused_yeelight power supply'...
[11:59:24][D][text_sensor:015]: 'unused_yeelight Esphome Version': Sending state '1.15.3 Feb 25 2021, 11:57:31'
[11:59:24][C][wifi:033]: Setting up WiFi...
[11:59:24][I][wifi:194]: WiFi Connecting to 'xxxxxxxx'...
[11:59:24][D][sensor:092]: 'unused_yeelight Uptime': Sending state 0.00001 days with 0 decimals of accuracy
[11:59:24][D][adc:056]: 'unused_yeelight power supply': Got voltage=3.90V
[11:59:24][D][sensor:092]: 'unused_yeelight power supply': Sending state 3.90000 V with 2 decimals of accuracy
[11:59:24][D][esp32_ble_tracker:544]: Found device 50:XX:XX:XX:XX:XX RSSI=-62
[11:59:24][D][esp32_ble_tracker:565]:   Address Type: PUBLIC
[11:59:24][D][esp32_ble_tracker:544]: Found device 49:XX:XX:XX:XX:XX RSSI=-91
[11:59:24][D][esp32_ble_tracker:565]:   Address Type: RANDOM
[11:59:29]E (6637) task_wdt: Task watchdog got triggered. The following tasks did not reset the watchdog in time:
[11:59:29]E (6637) task_wdt:  - IDLE0 (CPU 0)
[11:59:29]E (6637) task_wdt: Tasks currently running:
[11:59:29]E (6637) task_wdt: CPU 0: loopTask
[11:59:29]E (6637) task_wdt: Aborting.
[11:59:29]abort() was called at PC 0x400ea723 on core 0
[11:59:29]
[11:59:29]Backtrace: 0x40091698:0x3ffbe520 0x400918a9:0x3ffbe540 0x400ea723:0x3ffbe560 0x4008494e:0x3ffbe580 0x4000bfed:0x3ffcdb20 0x4008f135:0x3ffcdb30 0x4008e28f:0x3ffcdb50 0x400d8df1:0x3ffcdb90 0x401df9c9:0x3ffcdc30 0x401dfa95:0x3ffcdc50 0x400e0959:0x3ffcdc70 0x400e3632:0x3ffcdcc0 0x400e8973:0x3ffcdf50 0x4008e535:0x3ffcdf70
WARNING Found stack trace! Trying to decode it
WARNING Decoded 0x40091698: invoke_abort at /home/paul/src/esp32-arduino-lib-builder/esp-idf/components/esp32/panic.c:707
WARNING Decoded 0x400918a9: abort at /home/paul/src/esp32-arduino-lib-builder/esp-idf/components/esp32/panic.c:707
WARNING Decoded 0x400ea723: task_wdt_isr at /home/paul/src/esp32-arduino-lib-builder/esp-idf/components/esp32/task_wdt.c:252
WARNING Decoded 0x4008494e: _xt_lowint1 at /home/paul/src/esp32-arduino-lib-builder/esp-idf/components/freertos/xtensa_vectors.S:1154
WARNING Decoded 0x4008f135: vTaskExitCritical at /home/paul/src/esp32-arduino-lib-builder/esp-idf/components/freertos/tasks.c:3507
WARNING Decoded 0x4008e28f: xQueueGenericReceive at /home/paul/src/esp32-arduino-lib-builder/esp-idf/components/freertos/queue.c:2520
WARNING Decoded 0x400d8df1: esphome::esp32_ble_tracker::ESP32BLETracker::loop() at /home/sebastian/esphome/unused_yeelight/src/esphome/components/esp32_ble_tracker/esp32_ble_tracker.cpp:241
WARNING Decoded 0x401df9c9: esphome::Component::call_loop() at /home/sebastian/esphome/unused_yeelight/src/esphome/core/component.cpp:111
WARNING Decoded 0x401dfa95: esphome::Component::call() at /home/sebastian/esphome/unused_yeelight/src/esphome/core/component.cpp:111
WARNING Decoded 0x400e0959: esphome::Application::setup() at /home/sebastian/esphome/unused_yeelight/src/esphome/core/application.cpp:50 (discriminator 2)
WARNING Decoded 0x400e3632: setup() at /home/sebastian/esphome/unused_yeelight/src/main.cpp:360
WARNING Decoded 0x400e8973: loopTask(void*) at /home/sebastian/.platformio/packages/framework-arduinoespressif32@src-ff59aeb8b43c3669326fe991d70309ba/cores/esp32/main.cpp:14
WARNING Decoded 0x4008e535: vPortTaskWrapper at /home/paul/src/esp32-arduino-lib-builder/esp-idf/components/freertos/port.c:403
[11:59:29]
[11:59:29]Rebooting...
```
</details>


## GPIOs

### yeelink.light.ceil26

| Name                | Label  | ESP32 GPIO   | Stock firmware limits |
| ------------------- | ------ | ------------ |-----------------------|
| Warm white PWM      | W      | GPIO19       |           0.4V - 1.5V |
| Cold white PWM      | C      | GPIO21       |           0.5V - 3.0V |
| Night light PWM     | NL     | GPIO23       |                       |
| Power supply GPIO   | STB    | GPIO23       |                       |
| VCC measurement     | ADC1   | GPIO35       |                       |
| TXD                 | TP5    | GPIO1        |                       |
| RXD                 | TP4    | GPIO3        |                       |
| GPIO0               | TP3    | GPIO0        |                       |
| GND                 | TP2    | PIN1         |                       |
| 3V3                 | TP1    | PIN2         |                       |


```
# Pinout of the pin header at the bottom of the LED driver board

   CW -->o o<-- WW
  3V3 -->o o<-- NC
  GND -->o o<-- NC
  STB -->o o<-- NC
 ADC1 -->o o<-- NL
```

Please use 3V3 and GND of the pin header to power the daugther board / the ESP32 if you flash the ESP32 the first time. The ESP32 will enter the serial bootloader when GPIO0 (test point TP3) is held low (GND) on reset / power.

### yeelink.light.ceiling10

| Name                | Label  | ESP32 GPIO   | Stock firmware limits |
| ------------------- | ------ | ------------ |-----------------------|
| Warm white PWM      | W      | GPIO19       |         0.42V - 2.55V |
| Cold white PWM      | C      | GPIO21       |         0.41V - 2.51V |
| Night light PWM     | NL     | GPIO23       |                   N/A |
| Red PWM             | R      | GPIO33       |                       |
| Green PWM           | G      | GPIO26       |                       |
| Blue PWM            | B      | GPIO27       |                       |
| Power supply GPIO   | ON/OFF | GPIO22       |            3.08V / 0V |
| TXD                 | TX     | GPIO1        |                       |
| RXD                 | RX     | GPIO3        |                       |
| GPIO0               | IO0    | GPIO0        |                       |

The ESP32 will enter the serial bootloader when GPIO0 (test point IO0 at the back) is held low (GND) on reset / power.

### yeelink.light.ceiling8

Control board NOX-CTRL ESP-32D REV 4a. The connector J1 goes to the LED driver YLPW01YL
(constant current, cold and warm white channel, 0.9A each or 2x 0.45A together at 36-47V,
dimming range 5%-100%, max. 42W).

| Name                | Label  | ESP32 GPIO   | Stock firmware limits |
| ------------------- | ------ | ------------ |-----------------------|
| Warm white PWM      | D-W    | GPIO19       |                       |
| Cold white PWM      | D-C    | GPIO21       |                       |
| Night light PWM     | NL     | GPIO23       |                       |
| Power supply GPIO   | ON     | GPIO22       |                       |
| TXD                 | TXD    | GPIO1        |                       |
| RXD                 | RXD    | GPIO3        |                       |
| GPIO0               | GPIO0  | GPIO0        |                       |

The test pads TXD, RXD, GPIO0, GND and 3V3 are at the back of the board. The ESP32 will enter the serial bootloader when GPIO0 is held low (GND) on reset / power.

### yeelink.light.ceiling11

see [Yeelight Ceiling Light YLXD41YL](https://github.com/jaddel/ESPHome-Configurations/tree/master/Devices/Ceiling%20Yeelight%20YLXD41YL)
The ESP32 will enter the serial bootloader when GPIO0 (test point IO0 at the back) is held low (GND) on reset / power.


### yeelink.light.ceiling15

| Name                | Label  | ESP32 GPIO   | Stock firmware limits |
| ------------------- | ------ | ------------ |-----------------------|
| Warm white PWM      | W      | GPIO19       |         0.67V - 3.08V |
| Cold white PWM      | C      | GPIO21       |         0.67V - 3.08V |
| Night light PWM     | NL     | GPIO23       |          0.06V - 3.0V |
| VCC measurement     | ADC1   | GPIO36       |                  2.0V |
| VCC measurement     | ADC2   | GPIO32       |                 1.76V |
| TXD                 |        | GPIO1        |                       |
| RXD                 |        | GPIO3        |                       |
| GPIO0               | TP1    | GPIO0        |                       |

The ESP32 will enter the serial bootloader when GPIO0 (test point TP1 at the back) is held low (GND) on reset / power.

```
  ADC1 NL  WW GND           O  -- GND
   |   |   |   |            O  -- TXD
   8   6   4   2            O  -- RXD
   |   |   |   |           [O] -- 3V3
   o   o   o   o

   o   o   o   o
   |   |   |   |
   7   5   3   1
   |   |   |   |
  3V3 ADC2 CW GND
```

### yeelink.light.ceiling22, yeelink.light.ceila

| Name                | Label  | ESP32 GPIO   | Stock firmware limits |
| ------------------- | ------ | ------------ |-----------------------|
| Warm white PWM      | W      | GPIO19       | 14% - 50% duty cycle  |
| Cold white PWM      | C      | GPIO21       | 20% - 88% duty cycle  |
| Night light PWM     | NL     | GPIO23       | 10% - 100% duty cycle |
| VCC measurement     | ADC1   | GPIO36       |                       |
| Power supply GPIO   | STA    | GPIO22       |             3.3V / 0V |
| 3.3V                | TP1    |              |                       |
| GND                 | TP2    |              |                       |
| GPIO0               | TP3    | GPIO0        |                       |
| TXD                 | TP4    | GPIO1        |                       |
| RXD                 | TP5    | GPIO3        |                       |

The ESP32 will enter the serial bootloader when GPIO0 (test point TP3 at the back) is held low (GND) on reset / power.

### yeelink.light.ceilb

| Name                | Label  | ESP32 GPIO   | Stock firmware limits |
| ------------------- | ------ | ------------ |-----------------------|
| 3.3V                | TP1    |              |                       |
| GND                 | TP2    |              |                       |
| GPIO0               | TP3    | GPIO0        |                       |
| TXD                 | TP4    | GPIO1        |                       |
| RXD                 | TP5    | GPIO3        |                       |

### yeelink.light.ceiling20

| Name                | Label  | ESP32 GPIO   | Stock firmware limits |
| ------------------- | ------ | ------------ |-----------------------|
| 3.3V                | 3.3    | 3.3V         |                       |
| GND                 | GND    | GND          |                       |
| Red PWM             | R      | GPIO33       |                       |
| Green PWM           | G      | GPIO26       |                       |
| Blue PWM            | B      | GPIO27       |                       |
| Night Light PWM     | NC     | GPIO23       |                       |
| Power supply GPIO   | STA    | GPIO22       |             3.3V / 0V |
| Cold white PWM      | C      | GPIO21       |                 3.16V |
| Warm white PWM      | W      | GPIO19       |                 1.58V |
| TXD                 | TP5    | GPIO1        |                       |
| RXD                 | TP4    | GPIO3        |                       |
| GPIO0               | TP3    | GPIO0        |                       |


The ESP32 will enter the serial bootloader when GPIO0 (test point IO0 at the back) is held low (GND) on reset / power.

### yeelink.light.ceil43

| Name                | Label  | ESP32 GPIO   | Stock firmware limits |
| ------------------- | ------ | ------------ |-----------------------|
| Warm white PWM      | W      | GPIO19       |                       |
| Cold white PWM      | C      | GPIO21       |                       |
| Night Light PWM     |        | GPIO23       |                       |
| Red ambient PWM     | R      | GPIO33       |                       |
| Green ambient PWM   | G      | GPIO27       |                       |
| Blue ambient PWM    | B      | GPIO26       |                       |
| Front light data    |        | GPIO13       | SM16825E chain        |
| Power supply GPIO   |        | GPIO22       |                       |
| TXD                 | TXD    | GPIO1        |                       |
| RXD                 | RXD    | GPIO3        |                       |
| GPIO0               | IO0    | GPIO0        |                       |

The ESP32 will enter the serial bootloader when GPIO0 (IO0 pad) is held low (GND) on reset / power.

The stock firmware (2.1.7_0018) sends one frame of 9 x 80 bit plus the 32 bit current gain
word `0x4A94A51F` and maps the colors as OUTR = blue, OUTG = red, OUTB = green. It also limits
R + G + B to 381 (of 765) per segment.

### yeelink.light.ceil49

| Name                | Label  | ESP32 GPIO   | Stock firmware limits |
| ------------------- | ------ | ------------ |-----------------------|
| Warm white PWM      | Y      | GPIO18       |                       |
| Cold white PWM      | W      | GPIO19       |                       |
| Ambient light data  |        | GPIO16       | WS2811 chain          |
| Mains sense         | AC/ON  | GPIO22       |                       |
| TXD                 | TXD0   | GPIO1        |                       |
| RXD                 | RXD0   | GPIO3        |                       |
| GPIO0               | gpio0  | GPIO0        |                       |
| 3.3V                | 3v3    | 3.3V         |                       |
| GND                 | GND    | GND          |                       |

The ESP32 will enter the serial bootloader when GPIO0 (gpio0 pad) is held low (GND) on reset / power.

The module is soldered upright onto the LED board; to reach the pads it has to be
desoldered. Only GPIO16, GPIO18, GPIO19, GPIO22, 3.3V and GND go to the LED board.
The ESP32 is a single core variant (`CONFIG_FREERTOS_UNICORE`).

There is no power supply enable: GPIO22 follows the mains and is used to detect a
short off/on of the wall switch.

### yeelink.light.lamp9, yeelink.light.lampUNKNOWN

| Name                | Label           | ESP32 GPIO   | Stock firmware limits |
| ------------------- | --------------- | ------------ |-----------------------|
| Warm white PWM      |                 | GPIO2        |        0.226V - 3.28V |
| Cold white PWM      |                 | GPIO27       |        0.194V - 3.28V |
| Night light PWM     |                 | GPIO12       |        0.197V - 3.27V |
| Power supply GPIO   |                 | GPIO4        |                       |
| Button              |                 | GPIO14       |                       |
| TXD                 | TX, TP9         | GPIO1        |                       |
| RXD                 | RX, TP10        | GPIO3        |                       |
| GPIO0               | TP next to C37  | GPIO0        |                       |
| SCL (I2C)           |                 | GPIO18       |                       |
| SDA (I2C)           |                 | GPIO17       |                       |
| LED enable (YLCT03YL) |               | GPIO33       | see note below        |
| 3.3V                | +, TP7          | 3.3V         |                       |
| GND                 | -, TP8          | GND          |                       |

On the Pro (YLCT03YL), GPIO33 does not drive the charger status LED - it enables
the LED's supply rail through a transistor. The Qi charger drives the other half
of the circuit and decides the pattern itself, so **both** must be active for
the LED to light. Toggling GPIO33 with no phone on the charger does
nothing, which is easily mistaken for a dead LED or a wrong pin. The ESP32 has no
path to read charge state. Details in
[docs/yeelink-light-lamp9-staria-pro.md](docs/yeelink-light-lamp9-staria-pro.md).

### yeelink.light.ceiling24

| Name                | Label  | ESP32 GPIO   | Stock firmware limits |
| ------------------- | ------ | ------------ |-----------------------|
| Warm white PWM      |        | GPIO19       |                       |
| Cold white PWM      |        | GPIO21       |                       |
| VCC measurement     |        | GPIO36       |                       |
| VCC measurement     |        | GPIO32       |                       |
| TXD                 | TXD    | GPIO1        |                       |
| RXD                 | RXD    | GPIO3        |                       |
| GPIO0               | IO0    | GPIO0        |                       |
| 3.3V                | 3.3V   | 3.3V         |                       |
| GND                 | GND    | GND          |                       |

The ESP32 will enter the serial bootloader when GPIO0 (IO0 pad) is held low (GND) on reset / power.

### yilai.light.ceiling1

| Name                | Label  | ESP32 GPIO   |
| ------------------- | ------ | ------------ |
| Warm white PWM      | IO19   | GPIO19       |
| Cold white PWM      | IO21   | GPIO21       |
| TXD                 | TXD0   | GPIO1        |
| RXD                 | RXD0   | GPIO3        |
| GPIO0               | IO0    | GPIO0        |
| 3.3V                | 3V3    | 3.3V         |
| GND                 | GND    | GND          |

```
# Pinout of the pin header CON1 between the ESP32 board and the LED driver board

 IO21 -->o
 IO19 -->o
  GND -->o
  3V3 -->o
```

The pin header only carries GPIO19, GPIO21, GND and 3V3 (order of GND and 3V3 not
verified). TXD, RXD and GPIO0 are not routed to it, so they have to be soldered to the
pads of the ESP-WROOM-32D module. The ESP32 will enter the serial bootloader when
GPIO0 is held low (GND) on reset / power.

There is no power supply enable and no night light on this board.


## Disassembly

### YLXD76YL

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/012.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/thumbnails/012.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/002.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/thumbnails/002.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/003.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/thumbnails/003.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/004.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/thumbnails/004.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/011.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/thumbnails/011.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/005.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/thumbnails/005.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/006.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/thumbnails/006.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/007.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/thumbnails/007.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/010.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/thumbnails/010.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/008.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/thumbnails/008.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/013.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/thumbnails/013.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/014.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd76yl/thumbnails/014.jpg" width="18%">
</a>

### YLXD10YL

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd10yl/001.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd10yl/thumbnails/001.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd10yl/002.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd10yl/thumbnails/002.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd10yl/003.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd10yl/thumbnails/003.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd10yl/004.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd10yl/thumbnails/004.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd10yl/005.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd10yl/thumbnails/005.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd10yl/006.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd10yl/thumbnails/006.jpg" width="18%">
</a>


### YLXD41YL

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd41yl/001.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd41yl/thumbnails/001.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd41yl/002.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd41yl/thumbnails/002.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd41yl/003.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd41yl/thumbnails/003.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd41yl/004.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd41yl/thumbnails/004.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd41yl/005.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd41yl/thumbnails/005.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd41yl/006.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd41yl/thumbnails/006.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd41yl/007.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd41yl/thumbnails/007.jpg" width="18%">
</a>


### C2001C550

Remove the single safety screw on the back and rotate the cover counterclockwise.

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/001.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/thumbnails/001.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/002.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/thumbnails/002.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/003.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/thumbnails/003.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/003.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/thumbnails/003.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/004.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/thumbnails/004.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/005.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/thumbnails/005.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/006.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/thumbnails/006.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/007.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/thumbnails/007.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/008.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/thumbnails/008.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/009.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/thumbnails/009.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/010.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/thumbnails/010.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/011.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/c2001c550/thumbnails/011.jpg" width="18%">
</a>


### YLDL01YL

The grey plastic frame can easily be removed with a credit card between the outer white body and the grey frame. It is just clipped into place. Kudos to @fhloston.

References, sources & inspiration:

  * https://templates.blakadder.com/yeelight_YLDL01YL.html
  * https://photos.app.goo.gl/T3F4aaXuYgvFXRmi7
  * https://github.com/arendst/Tasmota/discussions/10762

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/yldl01yl/001.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/yldl01yl/thumbnails/001.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/yldl01yl/002.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/yldl01yl/thumbnails/002.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/yldl01yl/003.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/yldl01yl/thumbnails/003.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/yldl01yl/004.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/yldl01yl/thumbnails/004.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/yldl01yl/005.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/yldl01yl/thumbnails/005.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/yldl01yl/006.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/yldl01yl/thumbnails/006.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/yldl01yl/007.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/yldl01yl/thumbnails/007.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/yldl01yl/008.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/yldl01yl/thumbnails/008.jpg" width="18%">
</a>


### YLXD42YL

Rotate the cover counterclockwise.

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd42yl/001.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd42yl/thumbnails/001.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd42yl/002.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd42yl/thumbnails/002.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd42yl/003.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd42yl/thumbnails/003.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd42yl/004.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd42yl/thumbnails/004.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd42yl/005.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd42yl/thumbnails/005.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd42yl/006.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd42yl/thumbnails/006.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd42yl/007.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd42yl/thumbnails/007.jpg" width="18%">
</a>

### YLCT02YL

Remove the 4 screws under the foot. The lower shell is held by 8 clips and can be separated with a plastic card and some force.

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylct02yl/001.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylct02yl/thumbnails/001.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylct02yl/002.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylct02yl/thumbnails/002.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylct02yl/003.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylct02yl/thumbnails/003.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylct02yl/004.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylct02yl/thumbnails/004.jpg" width="18%">
</a>

### YLXD50YL

Remove the cover counterclockwise, disconnect from the AC (be safe!), pull out the RGB - C - W connectors (mark one of the last two). Unscrew the 2 screws from the base, and you can remove the controller box.
Pick a flat screwdriver/plastic card and remove the plastic base from the box. Sometimes its harder, because the thermalpad. Pull out the PCB from the box, and you can remove the ESP module. Maybe some cleaning required from the glue.
The test points are in the back of the ESP's PCB.

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd50yl/001.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd50yl/thumbnails/001.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd50yl/002.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd50yl/thumbnails/002.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd50yl/003.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd50yl/thumbnails/003.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd50yl/004.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd50yl/thumbnails/004.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd50yl/005.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd50yl/thumbnails/005.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd50yl/006.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxd50yl/thumbnails/006.jpg" width="18%">
</a>

### MJXDD01SYL
The disassembly process is almost, if not exactly the same, as with YLXD50YL. MJXDD01SYL seems a re-labled YLXD50YL.

Rotate the cover counterclockwise to remove the cover. Now you can see the outside of the board's housing.
Unscrew the screws and unplug the two connectors. Now you can detach the housing from the base.
On the back of the housing you need to remove the cover. Now you can take out the PCB from the housing.
Unplug the ESP32 from the socket. Maybe you need to remove a bit of the glue between the PCM and the ESP32.

The Test Points (TP) are on the back side of the ESP32 module. The font is very small, maybe you need a magnifying glass.

To solder some wires to the TPs you need a bit of experience. Since other components are located very close to the TPs.

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/mjxdd01syl/001.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/mjxdd01syl/thumbnails/001.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/mjxdd01syl/002.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/mjxdd01syl/thumbnails/002.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/mjxdd01syl/003.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/mjxdd01syl/thumbnails/003.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/mjxdd01syl/004.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/mjxdd01syl/thumbnails/004.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/mjxdd01syl/005.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/mjxdd01syl/thumbnails/005.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/mjxdd01syl/006.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/mjxdd01syl/thumbnails/006.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/mjxdd01syl/007.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/mjxdd01syl/thumbnails/007.jpg" width="18%">
</a>

### YLXDD-0033
To disasemble the unit, use a prying tool to un-clip the top part. There are no screws nor glue, only clips all around the ceiling light.

When flashing the YLXDD-00xx series you'll need an external 3.3V power supply and pull the enable (EN) pin to 3.3V.

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxdd0033/001.webp" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxdd0033/thumbnails/001.webp" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxdd0033/002.webp" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxdd0033/thumbnails/002.webp" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxdd0033/003.webp" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxdd0033/thumbnails/003.webp" width="18%">
</a>

<a href="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxdd0033/004.webp" target="_blank">
<img src="https://raw.githubusercontent.com/syssi/esphome-yeelight-ceiling-light/main/images/ylxdd0033/thumbnails/004.webp" width="18%">
</a>

### YLXD62YI
Rotate the cover counterclockwise to remove the cover. Unscrew the 220VAC L and N Wires. Remove three screws on the transparent diffusor.
Now the PCB is completely exposed and unmounted from the base.
3.3V, GND, TXD, RXD and IO0 Pads are clearly visible on the main PCB near ESP32 board.
To flash ESP32 you need to solder the wires onto that test points.


<a href="https://raw.githubusercontent.com/justr0st/esphome-yeelight-ceiling-light/main/images/ylxd62yi/001.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/justr0st/esphome-yeelight-ceiling-light/main/images/ylxd62yi/thumbnails/001.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/justr0st/esphome-yeelight-ceiling-light/main/images/ylxd62yi/002.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/justr0st/esphome-yeelight-ceiling-light/main/images/ylxd62yi/thumbnails/002.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/justr0st/esphome-yeelight-ceiling-light/main/images/ylxd62yi/003.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/justr0st/esphome-yeelight-ceiling-light/main/images/ylxd62yi/thumbnails/003.jpg" width="18%">
</a>

<a href="https://raw.githubusercontent.com/justr0st/esphome-yeelight-ceiling-light/main/images/ylxd62yi/004.jpg" target="_blank">
<img src="https://raw.githubusercontent.com/justr0st/esphome-yeelight-ceiling-light/main/images/ylxd62yi/thumbnails/004.jpg" width="18%">
</a>

### YLPW13YL

Disconnect from power before removing the cover. The cover is held by multiple clips on two sides. Use something flat to
completely unclip one side. The ESP32 is located on the main PCB and can be easily removed. Carefully remove the glue;
this can be done with your fingers. The test points are on the back of the ESP32 module. You will need to solder some
wires to the test points (TPs). Images are under [images/ylpw13yl](./images/ylpw13yl#readme).

<a href="./images/ylpw13yl/001.jpg" target="_blank">
<img src="./images/ylpw13yl/thumbnails/001.jpg">
</a>

<a href="./images/ylpw13yl/002.jpg" target="_blank">
<img src="./images/ylpw13yl/thumbnails/002.jpg">
</a>

<a href="./images/ylpw13yl/003.jpg" target="_blank">
<img src="./images/ylpw13yl/thumbnails/003.jpg">
</a>

<a href="./images/ylpw13yl/004.jpg" target="_blank">
<img src="./images/ylpw13yl/thumbnails/004.jpg">
</a>

<a href="./images/ylpw13yl/005.jpg" target="_blank">
<img src="./images/ylpw13yl/thumbnails/005.jpg">
</a>

* Reported firmware was `yeelink.light.ceila`. No RGB, only CW and WW.
* Uses same module as `yeelink.light.ceil20` or `yeelink.light.ceiling22` (single-core ESP32-WROOM-32D).
* Configuration file is [yeelink_light_ceila.yaml](./yeelink_light_ceila.yaml) that behaves a lot like original
  (but no color temperature control yet). Remove remote config if you have problems with it, or don't plan to use it.
