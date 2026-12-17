#include "gesture_rotary.h"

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

  auto *group = lv_group_get_default();
  if (group == nullptr) {
    ESP_LOGE(TAG, "LVGL default group is not initialized");
    this->mark_failed();
    return;
  }

  this->key_indev_ = lv_indev_create();
  if (this->key_indev_ == nullptr) {
    ESP_LOGE(TAG, "Could not create LVGL keypad input device");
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

  ESP_LOGI(TAG, "Registered virtual LVGL keypad input device");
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
    this->send_enter_();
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
  this->on_clockwise_while_pressed_callback_.call();
}

void GestureRotary::on_anticlockwise_() {
  if (!this->button_pressed_) {
    this->send_key_(LV_KEY_LEFT);
    return;
  }
  if (this->long_press_sent_)
    return;

  this->rotated_while_pressed_ = true;
  this->on_anticlockwise_while_pressed_callback_.call();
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

void GestureRotary::send_key_(uint32_t key) { this->queue_key_(key); }

void GestureRotary::send_enter_() { this->queue_key_(LV_KEY_ENTER); }

}  // namespace gesture_rotary
}  // namespace esphome
