#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <utility>

#include "esphome/core/automation.h"
#include "esphome/core/component.h"
#include "esphome/components/binary_sensor/binary_sensor.h"
#include "esphome/components/rotary_encoder/rotary_encoder.h"
#include "esphome/components/lvgl/lvgl_esphome.h"

namespace esphome {
namespace gesture_rotary {

class GestureRotary : public Component, public Parented<lvgl::LvglComponent> {
 public:
  void set_pulse(rotary_encoder::RotaryEncoderSensor *pulse) { this->pulse_ = pulse; }
  void set_button(binary_sensor::BinarySensor *button) { this->button_ = button; }
  void set_long_press_time(uint32_t time) { this->long_press_time_ = time; }
  void set_gesture_distance(uint16_t distance) { this->gesture_distance_ = distance; }

  template<typename F> void add_on_clockwise_callback(F &&callback) {
    this->on_clockwise_callback_.add(std::forward<F>(callback));
  }
  template<typename F> void add_on_anticlockwise_callback(F &&callback) {
    this->on_anticlockwise_callback_.add(std::forward<F>(callback));
  }
  template<typename F> void add_on_press_callback(F &&callback) {
    this->on_press_callback_.add(std::forward<F>(callback));
  }
  template<typename F> void add_on_release_callback(F &&callback) {
    this->on_release_callback_.add(std::forward<F>(callback));
  }
  template<typename F> void add_on_click_callback(F &&callback) {
    this->on_click_callback_.add(std::forward<F>(callback));
  }

  void setup() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::PROCESSOR - 5; }

 protected:
  void click();
  struct Sample {
    lv_point_t point{};
    lv_indev_state_t state{LV_INDEV_STATE_RELEASED};
  };

  static constexpr size_t QUEUE_SIZE = 48;

  static void read_cb(lv_indev_t *indev, lv_indev_data_t *data);
  static void indev_event_cb(lv_event_t *event);

  void on_clockwise_();
  void on_anticlockwise_();
  void on_button_state_(bool pressed);
  bool queue_swipe_(int16_t dx, int16_t dy);
  bool queue_sample_(int16_t x, int16_t y, lv_indev_state_t state);

  rotary_encoder::RotaryEncoderSensor *pulse_{nullptr};
  binary_sensor::BinarySensor *button_{nullptr};
  lv_indev_t *indev_{nullptr};

  std::array<Sample, QUEUE_SIZE> queue_{};
  size_t queue_head_{0};
  size_t queue_size_{0};

  bool button_pressed_{false};
  bool rotated_while_pressed_{false};
  bool long_press_sent_{false};
  uint32_t press_started_{0};

  uint32_t long_press_time_{2000};
  uint16_t gesture_distance_{80};
  int16_t start_x_{0};
  int16_t start_y_{15};
  int16_t last_x_{0};
  int16_t last_y_{15};

  CallbackManager<void()> on_clockwise_callback_{};
  CallbackManager<void()> on_anticlockwise_callback_{};
  CallbackManager<void()> on_press_callback_{};
  CallbackManager<void()> on_release_callback_{};
  CallbackManager<void()> on_click_callback_{};
};


}  // namespace gesture_rotary
}  // namespace esphome
