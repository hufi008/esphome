#include "lvgl_event.h"

namespace esphome {
namespace lvgl_event {

void LvglClickAction::play() {
  auto *page = this->get_parent()->get_screen_active();
  if (page != nullptr) {
    lv_obj_send_event(page, LV_EVENT_CLICKED, nullptr);
  }
}

}  // namespace lvgl_event
}  // namespace esphome
