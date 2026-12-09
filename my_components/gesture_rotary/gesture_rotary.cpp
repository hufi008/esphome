#include "gesture_rotary.h"

#include <algorithm>

#include "esphome/core/log.h"

namespace esphome {
namespace gesture_rotary {

static const char *const TAG = "gesture_rotary";

void GestureRotary::setup() {
  auto *display = this->get_parent()->get_disp();
  if (display == nullptr) {
    ESP_LOGE(TAG, "LVGL display is not initialized");
    this->mark_failed();
    return;
  }

  const uint32_t width = lv_display_get_horizontal_resolution(display);
  const uint32_t height = lv_display_get_vertical_resolution(display);
  if (width < 2 || height < 2) {
    ESP_LOGE(TAG, "Invalid LVGL display dimensions");
    this->mark_failed();
    return;
  }

  this->start_x_ = static_cast<int16_t>(width / 2);
  // The MusicBox status bar is 30 px high. The synthetic pointer starts
  // inside it so the existing native LVGL swipe handlers receive the gesture.
  this->start_y_ = static_cast<int16_t>(std::min<uint32_t>(15, height - 1));
  this->last_x_ = this->start_x_;
  this->last_y_ = this->start_y_;

  this->indev_ = lv_indev_create();
  if (this->indev_ == nullptr) {
    ESP_LOGE(TAG, "Could not create LVGL pointer input device");
    this->mark_failed();
    return;
  }

  lv_indev_set_type(this->indev_, LV_INDEV_TYPE_POINTER);
  lv_indev_set_display(this->indev_, display);
  // The rotary implements its own long-press gesture; suppress LVGL's
  // ordinary pointer long-press event on this virtual input device.
  lv_indev_set_long_press_time(this->indev_, UINT16_MAX);
  lv_indev_set_user_data(this->indev_, this);
  lv_indev_set_read_cb(this->indev_, &GestureRotary::read_cb);
  lv_indev_add_event_cb(this->indev_, &GestureRotary::indev_event_cb, LV_EVENT_GESTURE, this);

  this->pulse_->register_listener([this](int32_t count) { this->on_pulse_(count); });
  this->button_->add_on_state_callback([this](bool pressed) { this->on_button_state_(pressed); });

  ESP_LOGI(TAG, "Registered virtual LVGL pointer input device");
}

void GestureRotary::dump_config() {
  ESP_LOGCONFIG(TAG, "Gesture Rotary:");
  ESP_LOGCONFIG(TAG, "  Long press time: %u ms", this->long_press_time_);
  ESP_LOGCONFIG(TAG, "  Gesture distance: %u px", this->gesture_distance_);
}

void GestureRotary::loop() {
  if (!this->button_pressed_ || this->rotated_while_pressed_ || this->long_press_sent_)
    return;

  if (millis() - this->press_started_ < this->long_press_time_)
    return;

  if (this->queue_swipe_(0, static_cast<int16_t>(this->gesture_distance_))) {
    this->long_press_sent_ = true;
    ESP_LOGD(TAG, "Button hold recognized as swipe down");
  }
}

void GestureRotary::on_button_state_(bool pressed) {
  if (pressed) {
    this->button_pressed_ = true;
    this->press_started_ = millis();
    this->rotated_while_pressed_ = false;
    this->long_press_sent_ = false;
  } else {
    this->button_pressed_ = false;
  }
}

void GestureRotary::on_pulse_(int32_t count) {
  if (!this->pulse_count_initialized_) {
    this->last_pulse_count_ = count;
    this->pulse_count_initialized_ = true;
    return;
  }

  const int32_t delta = count - this->last_pulse_count_;
  this->last_pulse_count_ = count;

  if (!this->button_pressed_ || this->long_press_sent_ || delta == 0)
    return;

  this->rotated_while_pressed_ = true;
  const int32_t steps = delta > 0 ? delta : -delta;
  for (int32_t i = 0; i < steps; i++) {
    // ESPHome's rotary encoder increments clockwise. The existing MusicBox
    // behavior maps clockwise to the next page (a left swipe).
    const int16_t dx = delta > 0 ? -static_cast<int16_t>(this->gesture_distance_)
                                 : static_cast<int16_t>(this->gesture_distance_);
    if (!this->queue_swipe_(dx, 0))
      break;
  }
}

bool GestureRotary::queue_swipe_(int16_t dx, int16_t dy) {
  if (this->queue_size_ + 3 > QUEUE_SIZE) {
    ESP_LOGW(TAG, "Gesture queue full; dropping rotary gesture");
    return false;
  }

  auto *display = this->get_parent()->get_disp();
  const int32_t width = lv_display_get_horizontal_resolution(display);
  const int32_t height = lv_display_get_vertical_resolution(display);
  const int16_t end_x = static_cast<int16_t>(
      std::clamp<int32_t>(static_cast<int32_t>(this->start_x_) + dx, 0, width - 1));
  const int16_t end_y = static_cast<int16_t>(
      std::clamp<int32_t>(static_cast<int32_t>(this->start_y_) + dy, 0, height - 1));

  this->queue_sample_(this->start_x_, this->start_y_, LV_INDEV_STATE_PRESSED);
  this->queue_sample_(end_x, end_y, LV_INDEV_STATE_PRESSED);
  this->queue_sample_(end_x, end_y, LV_INDEV_STATE_RELEASED);
  return true;
}

bool GestureRotary::queue_sample_(int16_t x, int16_t y, lv_indev_state_t state) {
  if (this->queue_size_ >= QUEUE_SIZE)
    return false;

  const size_t tail = (this->queue_head_ + this->queue_size_) % QUEUE_SIZE;
  this->queue_[tail].point.x = x;
  this->queue_[tail].point.y = y;
  this->queue_[tail].state = state;
  this->queue_size_++;
  return true;
}

void GestureRotary::read_cb(lv_indev_t *indev, lv_indev_data_t *data) {
  auto *self = static_cast<GestureRotary *>(lv_indev_get_user_data(indev));
  if (self->queue_size_ == 0) {
    data->point.x = self->last_x_;
    data->point.y = self->last_y_;
    data->state = LV_INDEV_STATE_RELEASED;
    data->continue_reading = false;
    return;
  }

  const Sample sample = self->queue_[self->queue_head_];
  self->queue_head_ = (self->queue_head_ + 1) % QUEUE_SIZE;
  self->queue_size_--;

  self->last_x_ = static_cast<int16_t>(sample.point.x);
  self->last_y_ = static_cast<int16_t>(sample.point.y);
  data->point = sample.point;
  data->state = sample.state;
  // Process one sample per LVGL input timer tick so separate swipes are
  // delivered individually and page animations can complete between them.
  data->continue_reading = false;
}

void GestureRotary::indev_event_cb(lv_event_t *event) {
  auto *self = static_cast<GestureRotary *>(lv_event_get_user_data(event));
  if (self != nullptr && self->indev_ != nullptr)
    lv_indev_wait_release(self->indev_);
}

void GestureRotary::click() {
  if (this->rotated_while_pressed_ || this->long_press_sent_)
    return;

  auto *page = this->get_parent()->get_screen_active();
  if (page != nullptr)
    lv_obj_send_event(page, LV_EVENT_CLICKED, nullptr);
}

}  // namespace gesture_rotary
}  // namespace esphome
