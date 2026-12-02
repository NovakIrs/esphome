import esphome.codegen as cg
from esphome.components import sensor
import esphome.config_validation as cv
from esphome.const import (
    CONF_DISTANCE,
    CONF_ENERGY,
    DEVICE_CLASS_DISTANCE,
    ENTITY_CATEGORY_DIAGNOSTIC,
    ICON_PERCENT,
    ICON_SIGNAL,
    ICON_SIGNAL_DISTANCE_VARIANT,
    STATE_CLASS_MEASUREMENT,
    UNIT_CENTIMETER,
    UNIT_DECIBEL,
    UNIT_PERCENT,
)
from esphome.types import ConfigType

from . import CONF_LD2410S_ID, LD2410SComponent

DEPENDENCIES = ["ld2410s"]

CONF_CALIBRATION_PROGRESS = "calibration_progress"
CONF_ENERGY_MAX = "energy_max"
CONF_ENERGY_MIN = "energy_min"

GATE_COUNT = 16
# Sensors of each gate: config key, hub setter, and the define of the code that feeds it
_GATE_SENSORS = (
    # Highest energy in dB over the last second, while the standard_output switch is on
    (CONF_ENERGY, "set_energy_sensor", "USE_LD2410S_STANDARD_OUTPUT"),
    # Lowest peak and highest held level of 10 standard frames in a row, since the switch was turned on
    (CONF_ENERGY_MIN, "set_energy_min_sensor", "USE_LD2410S_ENERGY_LIMITS"),
    (CONF_ENERGY_MAX, "set_energy_max_sensor", "USE_LD2410S_ENERGY_LIMITS"),
)

CONFIG_SCHEMA = {
    cv.GenerateID(CONF_LD2410S_ID): cv.use_id(LD2410SComponent),
    cv.Optional(CONF_DISTANCE): sensor.sensor_schema(
        unit_of_measurement=UNIT_CENTIMETER,
        icon=ICON_SIGNAL_DISTANCE_VARIANT,
        accuracy_decimals=0,
        device_class=DEVICE_CLASS_DISTANCE,
        state_class=STATE_CLASS_MEASUREMENT,
    ),
    cv.Optional(CONF_CALIBRATION_PROGRESS): sensor.sensor_schema(
        unit_of_measurement=UNIT_PERCENT,
        icon=ICON_PERCENT,
        accuracy_decimals=0,
        entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
    ),
    **{
        cv.Optional(f"gate_{gate}"): cv.Schema(
            {
                cv.Optional(key): sensor.sensor_schema(
                    unit_of_measurement=UNIT_DECIBEL,
                    icon=ICON_SIGNAL,
                    accuracy_decimals=0,
                    state_class=STATE_CLASS_MEASUREMENT,
                    entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
                )
                for key, _, _ in _GATE_SENSORS
            }
        )
        for gate in range(GATE_COUNT)
    },
}


async def to_code(config: ConfigType) -> None:
    hub = await cg.get_variable(config[CONF_LD2410S_ID])
    sensors = sensor.sub_sensors(config)
    await sensors(CONF_DISTANCE, hub.set_distance_sensor)
    if CONF_CALIBRATION_PROGRESS in config:
        cg.add_define("USE_LD2410S_CALIBRATION")
    await sensors(CONF_CALIBRATION_PROGRESS, hub.set_calibration_progress_sensor)
    for gate in range(GATE_COUNT):
        gate_conf = config.get(f"gate_{gate}", {})
        for key, setter, define in _GATE_SENSORS:
            if (conf := gate_conf.get(key)) is not None:
                # Every gate sensor needs the standard frames
                cg.add_define("USE_LD2410S_STANDARD_OUTPUT")
                cg.add_define(define)
                cg.add(getattr(hub, setter)(gate, await sensor.new_sensor(conf)))
