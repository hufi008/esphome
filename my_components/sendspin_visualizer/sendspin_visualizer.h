#pragma once

#include "esphome/components/sendspin/sendspin_hub.h"

#include <sendspin/visualizer_role.h>

namespace esphome::sendspin_visualizer {

class SendspinVisualizer final : public sendspin_::SendspinChild,
                                 public sendspin::VisualizerRoleListener {
 public:
  void setup() override;
  void dump_config() override;

  void on_visualizer_stream_started(const sendspin::VisualizerStream &stream) override;
  void on_visualizer_stream_end() override;
  void on_visualizer_stream_clear() override;
};

}  // namespace esphome::sendspin_visualizer
