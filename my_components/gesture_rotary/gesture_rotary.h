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

// CAST-EXCEPTION: LVGL stores callback context as opaque void*; the keypad
// read callback must recover the owning GestureRotary instance.
class GestureRotary : public Component, public Parented<lvgl::LvglComponent> {
 public:
  void set_pulse(rotary_encoder::RotaryEncoderSensor *pulse) { this->pulse_ = pulse; }
  void set_button(binary_sensor::BinarySensor *button) { this->button_ = button; }
  void set_long_press_time(uint32_t time) { this->long_press_time_ = time; }

  template<typename F> void add_on_press_callback(F &&callback) {
    this->on_press_callback_.add(std::forward<F>(callback));
  }
  template<typename F> void add_on_release_callback(F &&callback) {
    this->on_release_callback_.add(std::forward<F>(callback));
  }
  template<typename F> void add_on_long_press_callback(F &&callback) {
    this->on_long_press_callback_.add(std::forward<F>(callback));
  }
  template<typename F> void add_on_clockwise_while_pressed_callback(F &&callback) {
    this->on_clockwise_while_pressed_callback_.add(std::forward<F>(callback));
  }
  template<typename F> void add_on_anticlockwise_while_pressed_callback(F &&callback) {
    this->on_anticlockwise_while_pressed_callback_.add(std::forward<F>(callback));
  }

  void setup() override;
  void dump_config() override;
  void loop() override;
  float get_setup_priority() const override { return setup_priority::PROCESSOR - 5; }

 protected:
  void send_key_(uint32_t key);
  void send_enter_();
  struct KeySample {
    uint32_t key{0};
    lv_indev_state_t state{LV_INDEV_STATE_RELEASED};
  };

  static constexpr size_t QUEUE_SIZE = 48;

  static void key_read_cb(lv_indev_t *indev, lv_indev_data_t *data);

  void on_clockwise_();
  void on_anticlockwise_();
  void on_button_state_(bool pressed);
  bool queue_key_(uint32_t key);

  rotary_encoder::RotaryEncoderSensor *pulse_{nullptr};
  binary_sensor::BinarySensor *button_{nullptr};
  lv_indev_t *key_indev_{nullptr};

  std::array<KeySample, QUEUE_SIZE> key_queue_{};
  size_t key_queue_head_{0};
  size_t key_queue_size_{0};
  uint32_t last_key_{0};

  bool button_pressed_{false};
  bool rotated_while_pressed_{false};
  bool long_press_sent_{false};
  uint32_t press_started_{0};

  uint32_t long_press_time_{5000};
  CallbackManager<void()> on_press_callback_{};
  CallbackManager<void()> on_release_callback_{};
  CallbackManager<void()> on_long_press_callback_{};
  CallbackManager<void()> on_clockwise_while_pressed_callback_{};
  CallbackManager<void()> on_anticlockwise_while_pressed_callback_{};
};


}  // namespace gesture_rotary
}  // namespace esphome
