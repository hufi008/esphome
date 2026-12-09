#pragma once

#include "esphome/core/automation.h"
#include "esphome/components/lvgl/lvgl_esphome.h"

namespace esphome {
namespace lvgl_event {

class LvglClickAction : public Action<>, public Parented<lvgl::LvglComponent> {
 protected:
  void play() override;
};

}  // namespace lvgl_event
}  // namespace esphome
