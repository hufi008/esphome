import esphome.codegen as cg
import esphome.config_validation as cv
from esphome import automation
from esphome.components import lvgl
from esphome.const import CONF_ID

DEPENDENCIES = ["lvgl"]

lvgl_event_ns = cg.esphome_ns.namespace("lvgl_event")
LvglClickAction = lvgl_event_ns.class_(
    "LvglClickAction",
    automation.Action,
    cg.Parented.template(lvgl.LvglComponent),
)

CONFIG_SCHEMA = cv.Schema({})


LVGL_EVENT_ACTION_SCHEMA = automation.maybe_simple_id(
    cv.Schema(
        {
            cv.GenerateID(): cv.use_id(lvgl.LvglComponent),
        }
    )
)


@automation.register_action(
    "lvgl_event.click",
    LvglClickAction,
    LVGL_EVENT_ACTION_SCHEMA,
    synchronous=True,
)
async def lvgl_event_click_to_code(config, action_id, template_arg, args):
    var = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(var, config[CONF_ID])
    return var


async def to_code(config):
    pass
