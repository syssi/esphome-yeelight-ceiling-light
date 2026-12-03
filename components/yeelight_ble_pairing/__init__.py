import esphome.codegen as cg
from esphome.components import ble_client, ble_device_base, text_sensor, xiaomi_ble
from esphome.components.const import CONF_REMOTE_ID
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_STATUS, CONF_TIMEOUT
from esphome.helpers import fnv1_hash
from esphome.types import ConfigType

CODEOWNERS = ["@syssi"]
DEPENDENCIES = ["ble_client", "xiaomi_ble"]
AUTO_LOAD = ["text_sensor"]
DOMAIN = "yeelight_ble_pairing"
MULTI_CONF = True

CONF_REMOTE_MAC = "remote_mac"

yeelight_ble_pairing_ns = cg.esphome_ns.namespace("yeelight_ble_pairing")
YeelightBlePairing = yeelight_ble_pairing_ns.class_(
    "YeelightBlePairing",
    cg.Component,
    ble_client.BLEClientNode,
    ble_device_base.ESPBTDeviceListener,
)


CONFIG_SCHEMA = (
    cv.Schema(
        {
            # The flash record is keyed by the id, so a generated id, which depends on the order of
            # the blocks, could hand a stored pairing to another block
            cv.Required(CONF_ID): cv.declare_id(YeelightBlePairing),
            cv.Required(CONF_REMOTE_ID): cv.use_id(xiaomi_ble.XiaomiPairableDevice),
            cv.Optional(
                CONF_TIMEOUT, default="60s"
            ): cv.positive_time_period_milliseconds,
            cv.Optional(CONF_STATUS): text_sensor.text_sensor_schema(icon="mdi:remote"),
            cv.Optional(CONF_REMOTE_MAC): text_sensor.text_sensor_schema(
                icon="mdi:bluetooth"
            ),
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
    .extend(ble_client.BLE_CLIENT_SCHEMA)
    .extend(ble_device_base.BLE_DEVICE_SCHEMA)
)


async def to_code(config: ConfigType) -> None:
    remote = await cg.get_variable(config[CONF_REMOTE_ID])
    var = cg.new_Pvariable(config[CONF_ID], remote)
    await cg.register_component(var, config)
    await ble_client.register_ble_node(var, config)
    await ble_device_base.register_ble_device(var, config)

    # Each pairing block keeps its own flash record, keyed by its id. Same key as the former
    # fnv1_hash_extend(fnv1_hash("yeelight_ble_pairing"), id) in C++, so stored pairings are kept.
    cg.add(var.set_preference_key(fnv1_hash(f"{DOMAIN}{config[CONF_ID].id}")))
    cg.add(var.set_pairing_timeout(config[CONF_TIMEOUT]))

    if CONF_STATUS in config:
        sens = await text_sensor.new_text_sensor(config[CONF_STATUS])
        cg.add(var.set_status_text_sensor(sens))
    if CONF_REMOTE_MAC in config:
        sens = await text_sensor.new_text_sensor(config[CONF_REMOTE_MAC])
        cg.add(var.set_remote_mac_text_sensor(sens))
