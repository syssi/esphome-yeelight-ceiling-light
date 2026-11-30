from esphome import automation
import esphome.codegen as cg
from esphome.components import ble_device_base, sensor, xiaomi_ble
import esphome.config_validation as cv
from esphome.const import (
    CONF_BINDKEY,
    CONF_ID,
    CONF_MAC_ADDRESS,
    CONF_ON_PRESS,
    DEVICE_CLASS_EMPTY,
    ICON_EMPTY,
    UNIT_EMPTY,
)
from esphome.core import HexInt
import esphome.final_validate as fv
from esphome.types import ConfigType

AUTO_LOAD = ["ble_device_base", "xiaomi_ble", "sensor"]
CODEOWNERS = ["@syssi"]
DOMAIN = "xiaomi_ylkg07yl"
MULTI_CONF = True

CONF_KEYCODE = "keycode"
CONF_ENCODER_VALUE = "encoder_value"
CONF_ACTION_TYPE = "action_type"

SENSORS = [
    CONF_KEYCODE,
    CONF_ENCODER_VALUE,
    CONF_ACTION_TYPE,
]

# CONF_ON_PRESS = "on_press"
CONF_ON_LONG_PRESS = "on_long_press"
CONF_ON_PRESS_AND_ROTATE = "on_press_and_rotate"
CONF_ON_ROTATE = "on_rotate"

ON_PRESS_ACTIONS = [
    CONF_ON_PRESS,
    CONF_ON_LONG_PRESS,
    CONF_ON_PRESS_AND_ROTATE,
    CONF_ON_ROTATE,
]

xiaomi_ylkg07yl_ns = cg.esphome_ns.namespace("xiaomi_ylkg07yl")
XiaomiYLKG07YL = xiaomi_ylkg07yl_ns.class_(
    "XiaomiYLKG07YL", xiaomi_ble.XiaomiEncryptedDevice, cg.Component
)


def validate_short_bind_key(value):
    value = cv.string_strict(value)
    parts = [value[i : i + 2] for i in range(0, len(value), 2)]
    if len(parts) != 12:
        raise cv.Invalid("Bind key must consist of 12 hexadecimal numbers")
    parts_int = []
    if any(len(part) != 2 for part in parts):
        raise cv.Invalid("Bind key must be format XX")
    for part in parts:
        try:
            parts_int.append(int(part, 16))
        except ValueError as err:
            raise cv.Invalid("Bind key must be hex values from 00 to FF") from err

    return "".join(f"{part:02X}" for part in parts_int)


CONFIG_SCHEMA = cv.All(
    ble_device_base.rename_legacy_hub_id("xiaomi_ylkg07yl"),
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(XiaomiYLKG07YL),
            # Both are required unless the dimmer is paired at runtime by yeelight_ble_pairing
            cv.Optional(CONF_MAC_ADDRESS): cv.mac_address,
            cv.Optional(CONF_BINDKEY): validate_short_bind_key,
            cv.Optional(CONF_KEYCODE): sensor.sensor_schema(
                unit_of_measurement=UNIT_EMPTY,
                icon=ICON_EMPTY,
                accuracy_decimals=0,
                device_class=DEVICE_CLASS_EMPTY,
            ),
            cv.Optional(CONF_ENCODER_VALUE): sensor.sensor_schema(
                unit_of_measurement=UNIT_EMPTY,
                icon=ICON_EMPTY,
                accuracy_decimals=0,
                device_class=DEVICE_CLASS_EMPTY,
            ),
            cv.Optional(CONF_ACTION_TYPE): sensor.sensor_schema(
                unit_of_measurement=UNIT_EMPTY,
                icon=ICON_EMPTY,
                accuracy_decimals=0,
                device_class=DEVICE_CLASS_EMPTY,
            ),
            cv.Optional(CONF_ON_PRESS): automation.validate_automation({}),
            cv.Optional(CONF_ON_LONG_PRESS): automation.validate_automation({}),
            cv.Optional(CONF_ON_PRESS_AND_ROTATE): automation.validate_automation({}),
            cv.Optional(CONF_ON_ROTATE): automation.validate_automation({}),
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
    .extend(ble_device_base.BLE_DEVICE_SCHEMA),
)


def _final_validate(config: ConfigType) -> ConfigType:
    if xiaomi_ble.is_paired_at_runtime(fv.full_config.get(), config[CONF_ID]):
        return config
    for key in (CONF_MAC_ADDRESS, CONF_BINDKEY):
        if key not in config:
            raise cv.Invalid(
                f"'{key}' is required unless the dimmer is paired by yeelight_ble_pairing"
            )
    return config


FINAL_VALIDATE_SCHEMA = _final_validate


async def to_code(config: ConfigType) -> None:
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await ble_device_base.register_ble_device(var, config)

    if CONF_MAC_ADDRESS in config:
        cg.add(var.set_address(config[CONF_MAC_ADDRESS].as_hex))
    if CONF_BINDKEY in config:
        # MiBeacon V4/V5 frames are encrypted with the 12 byte bindkey padded with 0xFF to 16 bytes
        bindkey = bytes.fromhex(config[CONF_BINDKEY]) + b"\xff" * 4
        cg.add(
            var.set_bindkey(cg.ArrayInitializer(*(HexInt(byte) for byte in bindkey)))
        )

    for key in SENSORS:
        if key in config:
            conf = config[key]
            sens = await sensor.new_sensor(conf)
            cg.add(getattr(var, f"set_{key}_sensor")(sens))

    callback_map = {
        CONF_ON_PRESS: ("add_on_press_callback", cg.int_),
        CONF_ON_LONG_PRESS: ("add_on_long_press_callback", cg.int_),
        CONF_ON_ROTATE: ("add_on_rotate_callback", cg.int_),
        CONF_ON_PRESS_AND_ROTATE: ("add_on_press_and_rotate_callback", cg.int_),
    }
    for action, (callback_name, arg_type) in callback_map.items():
        for conf in config.get(action, []):
            await automation.build_callback_automation(
                var, callback_name, [(arg_type, "x")], conf
            )
