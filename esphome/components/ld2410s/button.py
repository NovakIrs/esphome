import esphome.codegen as cg
from esphome.components import button
import esphome.config_validation as cv
from esphome.const import CONF_FACTORY_RESET, ENTITY_CATEGORY_CONFIG, ICON_PULSE
from esphome.types import ConfigType

from . import CONF_LD2410S_ID, LD2410SComponent

DEPENDENCIES = ["ld2410s"]

CONF_AUTO_CALIBRATION = "auto_calibration"
CONF_HOLD_FACTOR = "hold_factor"
CONF_SCAN_TIME = "scan_time"
CONF_TRIGGER_FACTOR = "trigger_factor"

CONFIG_SCHEMA = {
    cv.GenerateID(CONF_LD2410S_ID): cv.use_id(LD2410SComponent),
    cv.Optional(CONF_FACTORY_RESET): button.factory_reset_button_schema(
        button.ApplyButton
    ),
    # Defaults are the vendor's (trigger factor 2, hold factor 1, 120 s scan); the module documents no limits
    cv.Optional(CONF_AUTO_CALIBRATION): button.button_schema(
        button.ApplyButton,
        entity_category=ENTITY_CATEGORY_CONFIG,
        icon=ICON_PULSE,
    ).extend(
        {
            cv.Optional(CONF_TRIGGER_FACTOR, default=2): cv.int_range(min=1, max=65535),
            cv.Optional(CONF_HOLD_FACTOR, default=1): cv.int_range(min=1, max=65535),
            cv.Optional(CONF_SCAN_TIME, default="120s"): cv.All(
                cv.positive_time_period_seconds,
                cv.Range(
                    min=cv.TimePeriod(seconds=1), max=cv.TimePeriod(seconds=65535)
                ),
            ),
        }
    ),
}


async def to_code(config: ConfigType) -> None:
    hub = await cg.get_variable(config[CONF_LD2410S_ID])
    buttons = button.sub_buttons(config, parent=hub)
    if CONF_FACTORY_RESET in config:
        # The module has no reset command; the reset writes the default parameters and thresholds
        cg.add_define("USE_LD2410S_FACTORY_RESET")
        cg.add_define("USE_LD2410S_PARAMETERS")
        cg.add_define("USE_LD2410S_THRESHOLDS")
    await buttons(CONF_FACTORY_RESET, None, apply="factory_reset()")
    if (calibration := config.get(CONF_AUTO_CALIBRATION)) is not None:
        cg.add_define("USE_LD2410S_CALIBRATION")
        cg.add(
            hub.set_calibration(
                calibration[CONF_TRIGGER_FACTOR],
                calibration[CONF_HOLD_FACTOR],
                calibration[CONF_SCAN_TIME].total_seconds,
            )
        )
    await buttons(CONF_AUTO_CALIBRATION, None, apply="start_calibration()")
