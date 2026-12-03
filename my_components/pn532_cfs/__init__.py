import esphome.codegen as cg
from esphome import automation
from esphome.components import i2c, nfc
import esphome.config_validation as cv
from esphome.const import (
    CONF_ID,
    CONF_ON_FINISHED_WRITE,
    CONF_ON_TAG,
    CONF_ON_TAG_REMOVED,
    CONF_TRIGGER_ID,
)
from esphome.cpp_generator import MockObj
from esphome.types import ConfigType

# HUFI: Single local component combining the upstream PN532 core and I2C transport.
CODEOWNERS = ["@OttoWinter", "@jesserockz"]
AUTO_LOAD = ["binary_sensor", "nfc"]
DEPENDENCIES = ["i2c"]
MULTI_CONF = True

CONF_PN532_ID = "pn532_id"

pn532_ns = cg.esphome_ns.namespace("pn532")
PN532 = pn532_ns.class_("PN532", cg.PollingComponent)

# HUFI: Give the bundled I2C transport its own component-specific namespace and type.
pn532_cfs_i2c_ns = cg.esphome_ns.namespace("pn532_cfs_i2c")
PN532CFSI2C = pn532_cfs_i2c_ns.class_("PN532CFSI2C", PN532, i2c.I2CDevice)

PN532_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(PN532),
        cv.Optional(CONF_ON_TAG): automation.validate_automation(
            {
                cv.GenerateID(CONF_TRIGGER_ID): cv.declare_id(nfc.NfcOnTagTrigger),
            }
        ),
        cv.Optional(CONF_ON_FINISHED_WRITE): automation.validate_automation({}),
        cv.Optional(CONF_ON_TAG_REMOVED): automation.validate_automation(
            {
                cv.GenerateID(CONF_TRIGGER_ID): cv.declare_id(nfc.NfcOnTagTrigger),
            }
        ),
    }
).extend(cv.polling_component_schema("1s"))

# HUFI: The configured ID uses the component-specific I2C implementation class.
CONFIG_SCHEMA = cv.All(
    PN532_SCHEMA.extend(
        {
            cv.GenerateID(): cv.declare_id(PN532CFSI2C),
        }
    ).extend(i2c.i2c_device_schema(0x24))
)


_request_ontag_trigger_slot = cg.slot_counter("PN532_ON_TAG_TRIGGER_COUNT")
_request_ontagremoved_trigger_slot = cg.slot_counter(
    "PN532_ON_TAG_REMOVED_TRIGGER_COUNT"
)

_CALLBACK_AUTOMATIONS = (
    automation.CallbackAutomation(
        CONF_ON_FINISHED_WRITE, "add_on_finished_write_callback"
    ),
)


async def setup_pn532(var: MockObj, config: ConfigType) -> None:
    await cg.register_component(var, config)

    for conf in config.get(CONF_ON_TAG, []):
        trigger = cg.new_Pvariable(conf[CONF_TRIGGER_ID])
        _request_ontag_trigger_slot(str(var))
        cg.add(var.register_ontag_trigger(trigger))
        await automation.build_automation(
            trigger, [(cg.std_string, "x"), (nfc.NfcTagConstRef, "tag")], conf
        )

    for conf in config.get(CONF_ON_TAG_REMOVED, []):
        trigger = cg.new_Pvariable(conf[CONF_TRIGGER_ID])
        _request_ontagremoved_trigger_slot(str(var))
        cg.add(var.register_ontagremoved_trigger(trigger))
        await automation.build_automation(
            trigger, [(cg.std_string, "x"), (nfc.NfcTagConstRef, "tag")], conf
        )

    await automation.build_callback_automations(var, config, _CALLBACK_AUTOMATIONS)


async def to_code(config: ConfigType) -> None:
    var = cg.new_Pvariable(config[CONF_ID])
    await setup_pn532(var, config)
    await i2c.register_i2c_device(var, config)


automation.register_apply_condition(
    "pn532_cfs.is_writing",
    cv.Schema({cv.GenerateID(): cv.use_id(PN532CFSI2C)}),
    "is_writing()",
)
