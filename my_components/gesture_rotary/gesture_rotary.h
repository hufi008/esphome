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

// CAST-EXCEPTION: LVGL exposes callback context only as opaque void*; the two
// callback trampolines must recover the owning GestureRotary instance.
class GestureRotary : public Component, public Parented<lvgl::LvglComponent> {
 public:
  void set_pulse(rotary_encoder::RotaryEncoderSensor *pulse) { this->pulse_ = pulse; }
  void set_button(binary_sensor::BinarySensor *button) { this->button_ = button; }
  void set_long_press_time(uint32_t time) { this->long_press_time_ = time; }
  void set_gesture_distance(int32_t distance) { this->gesture_distance_ = distance; }

  template<typename F> void add_on_press_callback(F &&callback) {
    this->on_press_callback_.add(std::forward<F>(callback));
  }
  template<typename F> void add_on_release_callback(F &&callback) {
    this->on_release_callback_.add(std::forward<F>(callback));
  }
  template<typename F> void add_on_long_press_callback(F &&callback) {
    this->on_long_press_callback_.add(std::forward<F>(callback));
  }

  void setup() override;
  void dump_config() override;
  void loop() override;
  float get_setup_priority() const override { return setup_priority::PROCESSOR - 5; }

 protected:
  void click();
  void send_key_(uint32_t key);
  struct Sample {
    lv_point_t point{};
    lv_indev_state_t state{LV_INDEV_STATE_RELEASED};
  };
  struct KeySample {
    uint32_t key{0};
    lv_indev_state_t state{LV_INDEV_STATE_RELEASED};
  };

  static constexpr size_t QUEUE_SIZE = 48;

  static void read_cb(lv_indev_t *indev, lv_indev_data_t *data);
  static void key_read_cb(lv_indev_t *indev, lv_indev_data_t *data);
  static void indev_event_cb(lv_event_t *event);

  void on_clockwise_();
  void on_anticlockwise_();
  void on_button_state_(bool pressed);
  bool queue_swipe_(int32_t dx, int32_t dy);
  bool queue_sample_(int32_t x, int32_t y, lv_indev_state_t state);
  bool queue_key_(uint32_t key);

  rotary_encoder::RotaryEncoderSensor *pulse_{nullptr};
  binary_sensor::BinarySensor *button_{nullptr};
  lv_indev_t *indev_{nullptr};
  lv_indev_t *key_indev_{nullptr};

  std::array<Sample, QUEUE_SIZE> queue_{};
  size_t queue_head_{0};
  size_t queue_size_{0};

  std::array<KeySample, QUEUE_SIZE> key_queue_{};
  size_t key_queue_head_{0};
  size_t key_queue_size_{0};
  uint32_t last_key_{0};

  bool button_pressed_{false};
  bool rotated_while_pressed_{false};
  bool long_press_sent_{false};
  uint32_t press_started_{0};

  uint32_t long_press_time_{5000};
  int32_t gesture_distance_{80};
  int32_t start_x_{0};
  int32_t start_y_{15};
  int32_t last_x_{0};
  int32_t last_y_{15};

  CallbackManager<void()> on_press_callback_{};
  CallbackManager<void()> on_release_callback_{};
  CallbackManager<void()> on_long_press_callback_{};
};


}  // namespace gesture_rotary
}  // namespace esphome
