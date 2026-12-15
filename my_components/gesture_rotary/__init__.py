import esphome.codegen as cg
import esphome.config_validation as cv
from esphome import automation
from esphome.components import lvgl
from esphome.components.binary_sensor import BinarySensor
from esphome.components.rotary_encoder.sensor import RotaryEncoderSensor
from esphome.const import CONF_ID

DEPENDENCIES = ["lvgl", "binary_sensor"]

CONF_LVGL_ID = "lvgl_id"
CONF_PULSE = "pulse"
CONF_BUTTON = "button"
CONF_LONG_PRESS_TIME = "long_press_time"
CONF_ON_PRESS = "on_press"
CONF_ON_RELEASE = "on_release"
CONF_ON_LONG_PRESS = "on_long_press"
CONF_ON_CLOCKWISE_WHILE_PRESSED = "on_clockwise_while_pressed"
CONF_ON_ANTICLOCKWISE_WHILE_PRESSED = "on_anticlockwise_while_pressed"

gesture_rotary_ns = cg.esphome_ns.namespace("gesture_rotary")
GestureRotary = gesture_rotary_ns.class_(
    "GestureRotary",
    cg.Component,
    cg.Parented.template(lvgl.LvglComponent),
)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(GestureRotary),
        cv.Required(CONF_LVGL_ID): cv.use_id(lvgl.LvglComponent),
        cv.Required(CONF_PULSE): cv.use_id(RotaryEncoderSensor),
        cv.Required(CONF_BUTTON): cv.use_id(BinarySensor),
        cv.Optional(CONF_LONG_PRESS_TIME, default="5s"): cv.positive_time_period_milliseconds,
        cv.Optional(CONF_ON_PRESS): automation.validate_automation({}),
        cv.Optional(CONF_ON_RELEASE): automation.validate_automation({}),
        cv.Optional(CONF_ON_LONG_PRESS): automation.validate_automation({}),
        cv.Optional(CONF_ON_CLOCKWISE_WHILE_PRESSED): automation.validate_automation({}),
        cv.Optional(CONF_ON_ANTICLOCKWISE_WHILE_PRESSED): automation.validate_automation({}),
    }
).extend(cv.COMPONENT_SCHEMA)


CALLBACK_AUTOMATIONS = (
    automation.CallbackAutomation(CONF_ON_PRESS, "add_on_press_callback"),
    automation.CallbackAutomation(CONF_ON_RELEASE, "add_on_release_callback"),
    automation.CallbackAutomation(CONF_ON_LONG_PRESS, "add_on_long_press_callback"),
    automation.CallbackAutomation(CONF_ON_CLOCKWISE_WHILE_PRESSED, "add_on_clockwise_while_pressed_callback"),
    automation.CallbackAutomation(CONF_ON_ANTICLOCKWISE_WHILE_PRESSED, "add_on_anticlockwise_while_pressed_callback"),
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await cg.register_parented(var, config[CONF_LVGL_ID])

    pulse = await cg.get_variable(config[CONF_PULSE])
    cg.add(var.set_pulse(pulse))

    button = await cg.get_variable(config[CONF_BUTTON])
    cg.add(var.set_button(button))

    cg.add(var.set_long_press_time(config[CONF_LONG_PRESS_TIME].total_milliseconds))
    await automation.build_callback_automations(var, config, CALLBACK_AUTOMATIONS)
