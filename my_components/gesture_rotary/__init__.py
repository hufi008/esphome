import esphome.codegen as cg
import esphome.config_validation as cv
from esphome import automation
from esphome.components import lvgl
from esphome.components.binary_sensor import BinarySensor
from esphome.components.rotary_encoder.sensor import RotaryEncoderSensor
from esphome.const import CONF_ID

DEPENDENCIES = ["lvgl", "rotary_encoder", "binary_sensor"]

CONF_LVGL_ID = "lvgl_id"
CONF_PULSE = "pulse"
CONF_BUTTON = "button"
CONF_LONG_PRESS_TIME = "long_press_time"
CONF_GESTURE_DISTANCE = "gesture_distance"

gesture_rotary_ns = cg.esphome_ns.namespace("gesture_rotary")
GestureRotary = gesture_rotary_ns.class_(
    "GestureRotary",
    cg.Component,
    cg.Parented.template(lvgl.LvglComponent),
)
GestureRotaryClickAction = gesture_rotary_ns.class_(
    "GestureRotaryClickAction",
    automation.Action,
    cg.Parented.template(GestureRotary),
)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(GestureRotary),
        cv.Required(CONF_LVGL_ID): cv.use_id(lvgl.LvglComponent),
        cv.Required(CONF_PULSE): cv.use_id(RotaryEncoderSensor),
        cv.Required(CONF_BUTTON): cv.use_id(BinarySensor),
        cv.Optional(CONF_LONG_PRESS_TIME, default="2s"): cv.positive_time_period_milliseconds,
        cv.Optional(CONF_GESTURE_DISTANCE, default=80): cv.int_range(min=51, max=200),
    }
).extend(cv.COMPONENT_SCHEMA)


@automation.register_action(
    "gesture_rotary.click",
    GestureRotaryClickAction,
    automation.maybe_simple_id(
        cv.Schema(
            {
                cv.Required(CONF_ID): cv.use_id(GestureRotary),
            }
        )
    ),
    synchronous=True,
)
async def gesture_rotary_click_to_code(config, action_id, template_arg, args):
    var = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(var, config[CONF_ID])
    return var


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await cg.register_parented(var, config[CONF_LVGL_ID])

    pulse = await cg.get_variable(config[CONF_PULSE])
    cg.add(var.set_pulse(pulse))

    button = await cg.get_variable(config[CONF_BUTTON])
    cg.add(var.set_button(button))

    cg.add(var.set_long_press_time(config[CONF_LONG_PRESS_TIME].total_milliseconds))
    cg.add(var.set_gesture_distance(config[CONF_GESTURE_DISTANCE]))
