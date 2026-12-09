#pragma once

#include "esphome/core/automation.h"
#include "esphome/components/lvgl/lvgl_esphome.h"

namespace esphome {
namespace lvgl_event {

template<typename... Ts>
class LvglClickAction : public Action<Ts...>, public Parented<lvgl::LvglComponent> {
 protected:
  void play() override;
};

}  // namespace lvgl_event
}  // namespace esphome
