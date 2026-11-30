import esphome.codegen as cg
from esphome.components import ble_client, ble_device_base, text_sensor, xiaomi_ylyk01yl
from esphome.components.const import CONF_REMOTE_ID
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_STATUS, CONF_TIMEOUT
from esphome.types import ConfigType

CODEOWNERS = ["@syssi"]
DEPENDENCIES = ["ble_client", "xiaomi_ylyk01yl"]
AUTO_LOAD = ["text_sensor"]
DOMAIN = "ylyk01yl_pairing"

CONF_REMOTE_MAC = "remote_mac"

ylyk01yl_pairing_ns = cg.esphome_ns.namespace("ylyk01yl_pairing")
Ylyk01ylPairing = ylyk01yl_pairing_ns.class_(
    "Ylyk01ylPairing",
    cg.Component,
    ble_client.BLEClientNode,
    ble_device_base.ESPBTDeviceListener,
)

CONFIG_SCHEMA = (
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(Ylyk01ylPairing),
            cv.Required(CONF_REMOTE_ID): cv.use_id(xiaomi_ylyk01yl.XiaomiYLYK01YL),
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
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await ble_client.register_ble_node(var, config)
    await ble_device_base.register_ble_device(var, config)

    remote = await cg.get_variable(config[CONF_REMOTE_ID])
    cg.add(var.set_remote(remote))
    cg.add(var.set_pairing_timeout(config[CONF_TIMEOUT]))

    if CONF_STATUS in config:
        sens = await text_sensor.new_text_sensor(config[CONF_STATUS])
        cg.add(var.set_status_text_sensor(sens))
    if CONF_REMOTE_MAC in config:
        sens = await text_sensor.new_text_sensor(config[CONF_REMOTE_MAC])
        cg.add(var.set_remote_mac_text_sensor(sens))
