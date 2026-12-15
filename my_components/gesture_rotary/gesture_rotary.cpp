#include "gesture_rotary.h"

#include <algorithm>
#include <inttypes.h>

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

  const int32_t width = lv_display_get_horizontal_resolution(display);
  const int32_t height = lv_display_get_vertical_resolution(display);
  if (width < 2 || height < 2) {
    ESP_LOGE(TAG, "Invalid LVGL display dimensions");
    this->mark_failed();
    return;
  }

  this->start_x_ = width / 2;
  // The MusicBox status bar is 30 px high. The synthetic pointer starts
  // inside it so the existing native LVGL swipe handlers receive the gesture.
  this->start_y_ = std::min<int32_t>(15, height - 1);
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

  this->key_indev_ = lv_indev_create();
  if (this->key_indev_ == nullptr) {
    ESP_LOGE(TAG, "Could not create LVGL keypad input device");
    this->mark_failed();
    return;
  }

  auto *group = lv_group_get_default();
  if (group == nullptr) {
    ESP_LOGE(TAG, "LVGL default group is not initialized");
    this->mark_failed();
    return;
  }

  lv_indev_set_type(this->key_indev_, LV_INDEV_TYPE_KEYPAD);
  lv_indev_set_display(this->key_indev_, display);
  lv_indev_set_group(this->key_indev_, group);
  lv_indev_set_long_press_time(this->key_indev_, UINT16_MAX);
  lv_indev_set_user_data(this->key_indev_, this);
  lv_indev_set_read_cb(this->key_indev_, &GestureRotary::key_read_cb);

  this->pulse_->add_on_clockwise_callback([this]() { this->on_clockwise_(); });
  this->pulse_->add_on_anticlockwise_callback([this]() { this->on_anticlockwise_(); });
  this->button_->add_on_state_callback([this](bool pressed) { this->on_button_state_(pressed); });

  ESP_LOGI(TAG, "Registered virtual LVGL pointer and keypad input devices");
}

void GestureRotary::loop() {
  if (!this->button_pressed_ || this->rotated_while_pressed_ || this->long_press_sent_)
    return;

  if (millis() - this->press_started_ < this->long_press_time_)
    return;

  this->long_press_sent_ = true;
  ESP_LOGI(TAG, "Button held for %" PRIu32 " ms; triggering long press", this->long_press_time_);
  this->on_long_press_callback_.call();
}

void GestureRotary::dump_config() {
  ESP_LOGCONFIG(TAG, "Gesture Rotary:");
  ESP_LOGCONFIG(TAG, "  Long press time: %" PRIu32 " ms", this->long_press_time_);
  ESP_LOGCONFIG(TAG, "  Gesture distance: %" PRId32 " px", this->gesture_distance_);
}

void GestureRotary::on_button_state_(bool pressed) {
  if (pressed) {
    this->button_pressed_ = true;
    this->press_started_ = millis();
    this->rotated_while_pressed_ = false;
    this->long_press_sent_ = false;
    this->on_press_callback_.call();
    return;
  }

  this->button_pressed_ = false;
  if (!this->rotated_while_pressed_ && !this->long_press_sent_)
    this->click();
  this->on_release_callback_.call();
}

void GestureRotary::on_clockwise_() {
  if (!this->button_pressed_) {
    this->send_key_(LV_KEY_RIGHT);
    return;
  }
  if (this->long_press_sent_)
    return;

  this->rotated_while_pressed_ = true;
  this->queue_swipe_(-this->gesture_distance_, 0);
}

void GestureRotary::on_anticlockwise_() {
  if (!this->button_pressed_) {
    this->send_key_(LV_KEY_LEFT);
    return;
  }
  if (this->long_press_sent_)
    return;

  this->rotated_while_pressed_ = true;
  this->queue_swipe_(this->gesture_distance_, 0);
}

bool GestureRotary::queue_swipe_(int32_t dx, int32_t dy) {
  if (this->queue_size_ + 3 > QUEUE_SIZE) {
    ESP_LOGW(TAG, "Gesture queue full; dropping rotary gesture");
    return false;
  }

  auto *display = this->get_parent()->get_disp();
  const int32_t width = lv_display_get_horizontal_resolution(display);
  const int32_t height = lv_display_get_vertical_resolution(display);
  const int32_t end_x = std::clamp<int32_t>(this->start_x_ + dx, 0, width - 1);
  const int32_t end_y = std::clamp<int32_t>(this->start_y_ + dy, 0, height - 1);

  this->queue_sample_(this->start_x_, this->start_y_, LV_INDEV_STATE_PRESSED);
  this->queue_sample_(end_x, end_y, LV_INDEV_STATE_PRESSED);
  this->queue_sample_(end_x, end_y, LV_INDEV_STATE_RELEASED);
  return true;
}

bool GestureRotary::queue_sample_(int32_t x, int32_t y, lv_indev_state_t state) {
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

  self->last_x_ = sample.point.x;
  self->last_y_ = sample.point.y;
  data->point = sample.point;
  data->state = sample.state;
  // Process one sample per LVGL input timer tick so separate swipes are
  // delivered individually and page animations can complete between them.
  data->continue_reading = false;
}

void GestureRotary::key_read_cb(lv_indev_t *indev, lv_indev_data_t *data) {
  auto *self = static_cast<GestureRotary *>(lv_indev_get_user_data(indev));
  if (self->key_queue_size_ == 0) {
    data->key = self->last_key_;
    data->state = LV_INDEV_STATE_RELEASED;
    data->continue_reading = false;
    return;
  }

  const KeySample sample = self->key_queue_[self->key_queue_head_];
  self->key_queue_head_ = (self->key_queue_head_ + 1) % QUEUE_SIZE;
  self->key_queue_size_--;

  self->last_key_ = sample.key;
  data->key = sample.key;
  data->state = sample.state;
  data->continue_reading = false;
}

bool GestureRotary::queue_key_(uint32_t key) {
  if (this->key_queue_size_ + 2 > QUEUE_SIZE) {
    ESP_LOGW(TAG, "Keypad queue full; dropping rotary key");
    return false;
  }

  size_t tail = (this->key_queue_head_ + this->key_queue_size_) % QUEUE_SIZE;
  this->key_queue_[tail].key = key;
  this->key_queue_[tail].state = LV_INDEV_STATE_PRESSED;
  this->key_queue_size_++;

  tail = (this->key_queue_head_ + this->key_queue_size_) % QUEUE_SIZE;
  this->key_queue_[tail].key = key;
  this->key_queue_[tail].state = LV_INDEV_STATE_RELEASED;
  this->key_queue_size_++;
  return true;
}

void GestureRotary::indev_event_cb(lv_event_t *event) {
  auto *self = static_cast<GestureRotary *>(lv_event_get_user_data(event));
  if (self != nullptr && self->indev_ != nullptr)
    lv_indev_wait_release(self->indev_);
}

void GestureRotary::send_key_(uint32_t key) { this->queue_key_(key); }

void GestureRotary::click() { this->queue_key_(LV_KEY_ENTER); }

}  // namespace gesture_rotary
}  // namespace esphome
