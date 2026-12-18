import esphome.codegen as cg
import esphome.config_validation as cv

from esphome.components.sendspin import (
    CONF_SENDSPIN_ID,
    SendspinHub,
    request_visualizer_support,
    sendspin_library_ns,
)
from esphome.const import CONF_ID
from esphome.types import ConfigType

DEPENDENCIES = ["sendspin"]
CODEOWNERS = ["@hufi008"]

CONF_BUFFER_CAPACITY = "buffer_capacity"

sendspin_ns = cg.esphome_ns.namespace("sendspin_")
SendspinChild = sendspin_ns.class_(
    "SendspinChild", cg.Component, cg.Parented.template(SendspinHub)
)
visualizer_ns = cg.esphome_ns.namespace("sendspin_visualizer")
VisualizerRoleListener = sendspin_library_ns.class_("VisualizerRoleListener")

SendspinVisualizer = visualizer_ns.class_(
    "SendspinVisualizer",
    SendspinChild,
    VisualizerRoleListener,
)

VisualizerRoleConfig = sendspin_library_ns.struct("VisualizerRoleConfig")
VisualizerSupportObject = sendspin_library_ns.struct("VisualizerSupportObject")
VisualizerStreamConfig = sendspin_library_ns.struct("VisualizerStreamConfig")
VisualizerDataType = sendspin_library_ns.enum("VisualizerDataType", is_class=True)


def _request_roles(config: ConfigType) -> ConfigType:
    request_visualizer_support()
    return config


CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(SendspinVisualizer),
            cv.GenerateID(CONF_SENDSPIN_ID): cv.use_id(SendspinHub),
            cv.Optional(CONF_BUFFER_CAPACITY, default=1024): cv.int_range(
                min=1024, max=65535
            ),
        }
    ).extend(cv.COMPONENT_SCHEMA),
    _request_roles,
)


async def to_code(config: ConfigType) -> None:
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await cg.register_parented(var, config[CONF_SENDSPIN_ID])

    hub = await cg.get_variable(config[CONF_SENDSPIN_ID])

    support = cg.StructInitializer(
        VisualizerSupportObject,
        ("buffer_capacity", config[CONF_BUFFER_CAPACITY]),
    )
    # An empty types list registers the role without requesting visualization data.
    stream = cg.StructInitializer(
        VisualizerStreamConfig,
        ("types", [VisualizerDataType.F_PEAK]),
        ("rate_max", 1),
    )
    role_config = cg.new_variable(
        cg.unique_global_id("visualizer_config", VisualizerRoleConfig),
        cg.StructInitializer(
            VisualizerRoleConfig,
            ("support", support),
            ("stream", stream),
        ),
    )
    cg.add(hub.set_visualizer(var, cg.RawExpression(f"&{role_config}")))
