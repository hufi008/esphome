"""Expose the native Sendspin color role as one coherent palette."""

from esphome import automation
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.const import CONF_ID
from esphome.types import ConfigType

from esphome.components.sendspin import (
    CONF_SENDSPIN_ID,
    SendspinHub,
    request_color_support,
    sendspin_ns,
)

CODEOWNERS = ["@hufi008"]
DEPENDENCIES = ["sendspin"]

CONF_ON_PALETTE = "on_palette"
CONF_ON_CLEAR = "on_clear"
CONF_ON_PRIMARY = "on_primary"
CONF_ON_PRIMARY_CLEAR = "on_primary_clear"
CONF_ON_ACCENT = "on_accent"
CONF_ON_ACCENT_CLEAR = "on_accent_clear"
CONF_ON_BACKGROUND_DARK = "on_background_dark"
CONF_ON_BACKGROUND_DARK_CLEAR = "on_background_dark_clear"
CONF_ON_BACKGROUND_LIGHT = "on_background_light"
CONF_ON_BACKGROUND_LIGHT_CLEAR = "on_background_light_clear"
CONF_ON_DARK = "on_dark"
CONF_ON_DARK_CLEAR = "on_dark_clear"
CONF_ON_LIGHT = "on_light"
CONF_ON_LIGHT_CLEAR = "on_light_clear"

SendspinPalette = sendspin_ns.class_(
    "SendspinPalette",
    cg.Component,
    cg.Parented.template(SendspinHub),
)
Color = cg.esphome_ns.class_("Color")

_CALLBACK_AUTOMATIONS = (
    automation.CallbackAutomation(CONF_ON_PALETTE, "add_on_palette_callback"),
    automation.CallbackAutomation(CONF_ON_CLEAR, "add_on_clear_callback"),
    automation.CallbackAutomation(CONF_ON_PRIMARY, "add_on_primary_callback", [(Color, "x")]),
    automation.CallbackAutomation(CONF_ON_PRIMARY_CLEAR, "add_on_primary_clear_callback"),
    automation.CallbackAutomation(CONF_ON_ACCENT, "add_on_accent_callback", [(Color, "x")]),
    automation.CallbackAutomation(CONF_ON_ACCENT_CLEAR, "add_on_accent_clear_callback"),
    automation.CallbackAutomation(
        CONF_ON_BACKGROUND_DARK,
        "add_on_background_dark_callback",
        [(Color, "x")],
    ),
    automation.CallbackAutomation(
        CONF_ON_BACKGROUND_DARK_CLEAR,
        "add_on_background_dark_clear_callback",
    ),
    automation.CallbackAutomation(
        CONF_ON_BACKGROUND_LIGHT,
        "add_on_background_light_callback",
        [(Color, "x")],
    ),
    automation.CallbackAutomation(
        CONF_ON_BACKGROUND_LIGHT_CLEAR,
        "add_on_background_light_clear_callback",
    ),
    automation.CallbackAutomation(CONF_ON_DARK, "add_on_dark_callback", [(Color, "x")]),
    automation.CallbackAutomation(CONF_ON_DARK_CLEAR, "add_on_dark_clear_callback"),
    automation.CallbackAutomation(CONF_ON_LIGHT, "add_on_light_callback", [(Color, "x")]),
    automation.CallbackAutomation(CONF_ON_LIGHT_CLEAR, "add_on_light_clear_callback"),
)


def _request_color(config: ConfigType) -> ConfigType:
    request_color_support()
    return config


CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(SendspinPalette),
            cv.GenerateID(CONF_SENDSPIN_ID): cv.use_id(SendspinHub),
            cv.Optional(CONF_ON_PALETTE): automation.validate_automation({}),
            cv.Optional(CONF_ON_CLEAR): automation.validate_automation({}),
            cv.Optional(CONF_ON_PRIMARY): automation.validate_automation({}),
            cv.Optional(CONF_ON_PRIMARY_CLEAR): automation.validate_automation({}),
            cv.Optional(CONF_ON_ACCENT): automation.validate_automation({}),
            cv.Optional(CONF_ON_ACCENT_CLEAR): automation.validate_automation({}),
            cv.Optional(CONF_ON_BACKGROUND_DARK): automation.validate_automation({}),
            cv.Optional(CONF_ON_BACKGROUND_DARK_CLEAR): automation.validate_automation({}),
            cv.Optional(CONF_ON_BACKGROUND_LIGHT): automation.validate_automation({}),
            cv.Optional(CONF_ON_BACKGROUND_LIGHT_CLEAR): automation.validate_automation({}),
            cv.Optional(CONF_ON_DARK): automation.validate_automation({}),
            cv.Optional(CONF_ON_DARK_CLEAR): automation.validate_automation({}),
            cv.Optional(CONF_ON_LIGHT): automation.validate_automation({}),
            cv.Optional(CONF_ON_LIGHT_CLEAR): automation.validate_automation({}),
        }
    ),
    cv.only_on_esp32,
    _request_color,
)


async def to_code(config: ConfigType) -> None:
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await cg.register_parented(var, config[CONF_SENDSPIN_ID])
    await automation.build_callback_automations(var, config, _CALLBACK_AUTOMATIONS)
