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

CONF_RATE_MAX = "rate_max"
CONF_N_DISP_BINS = "n_disp_bins"
CONF_SCALE = "scale"
CONF_F_MIN = "f_min"
CONF_F_MAX = "f_max"
CONF_BUFFER_CAPACITY = "buffer_capacity"
CONF_LOUDNESS = "loudness"
CONF_F_PEAK = "f_peak"
CONF_PEAK = "peak"
CONF_SPECTRUM = "spectrum"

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
VisualizerSpectrumConfig = sendspin_library_ns.struct("VisualizerSpectrumConfig")
VisualizerDataType = sendspin_library_ns.enum("VisualizerDataType", is_class=True)
VisualizerSpectrumScale = sendspin_library_ns.enum(
    "VisualizerSpectrumScale", is_class=True
)

VISUALIZER_DATA_TYPES = [
    VisualizerDataType.enum("BEAT"),
    VisualizerDataType.enum("LOUDNESS"),
    VisualizerDataType.enum("F_PEAK"),
    VisualizerDataType.enum("SPECTRUM"),
    VisualizerDataType.enum("PEAK"),
]

VISUALIZER_SCALES = {
    "mel": VisualizerSpectrumScale.enum("MEL"),
    "log": VisualizerSpectrumScale.enum("LOG"),
    "lin": VisualizerSpectrumScale.enum("LIN"),
}


def _request_roles(config: ConfigType) -> ConfigType:
    request_visualizer_support()
    return config


def _validate_spectrum(config: ConfigType) -> ConfigType:
    if config[CONF_F_MIN] >= config[CONF_F_MAX]:
        raise cv.Invalid("f_min must be lower than f_max")
    return config


CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(SendspinVisualizer),
            cv.GenerateID(CONF_SENDSPIN_ID): cv.use_id(SendspinHub),
            cv.Optional(CONF_RATE_MAX, default=1): cv.int_range(min=1, max=60),
            cv.Optional(CONF_N_DISP_BINS, default=8): cv.int_range(min=1, max=32),
            cv.Optional(CONF_SCALE, default="mel"): cv.enum(
                VISUALIZER_SCALES, lower=True
            ),
            cv.Optional(CONF_F_MIN, default=40): cv.int_range(min=1, max=65535),
            cv.Optional(CONF_F_MAX, default=16000): cv.int_range(min=1, max=65535),
            cv.Optional(CONF_BUFFER_CAPACITY, default=4096): cv.int_range(
                min=1024, max=65535
            ),
            cv.Optional(CONF_LOUDNESS, default=True): cv.boolean,
            cv.Optional(CONF_F_PEAK, default=True): cv.boolean,
            cv.Optional(CONF_PEAK, default=True): cv.boolean,
            cv.Optional(CONF_SPECTRUM, default=True): cv.boolean,
        }
    ).extend(cv.COMPONENT_SCHEMA),
    _validate_spectrum,
    _request_roles,
)


async def to_code(config: ConfigType) -> None:
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await cg.register_parented(var, config[CONF_SENDSPIN_ID])

    hub = await cg.get_variable(config[CONF_SENDSPIN_ID])

    spectrum = cg.StructInitializer(
        VisualizerSpectrumConfig,
        ("n_disp_bins", config[CONF_N_DISP_BINS]),
        ("scale", config[CONF_SCALE]),
        ("f_min", config[CONF_F_MIN]),
        ("f_max", config[CONF_F_MAX]),
    )
    support = cg.StructInitializer(
        VisualizerSupportObject,
        ("buffer_capacity", config[CONF_BUFFER_CAPACITY]),
    )
    visualizer_data_types = [VisualizerDataType.enum("BEAT")]
    if config[CONF_LOUDNESS]:
        visualizer_data_types.append(VisualizerDataType.enum("LOUDNESS"))
    if config[CONF_F_PEAK]:
        visualizer_data_types.append(VisualizerDataType.enum("F_PEAK"))
    if config[CONF_PEAK]:
        visualizer_data_types.append(VisualizerDataType.enum("PEAK"))
    if config[CONF_SPECTRUM]:
        visualizer_data_types.append(VisualizerDataType.enum("SPECTRUM"))

    stream = cg.StructInitializer(
        VisualizerStreamConfig,
        ("types", visualizer_data_types),
        ("rate_max", config[CONF_RATE_MAX]),
        ("spectrum", spectrum),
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
