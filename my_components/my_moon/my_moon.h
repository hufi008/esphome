#pragma once

#include "esphome/core/component.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include "esphome/components/time/real_time_clock.h"
#include <string>
#include <cmath>

namespace esphome {
namespace my_moon {

const std::string MOON_KEYS[] = {
  "unknown",
  "new_moon", "waxing_crescent", "first_quarter", "waxing_gibbous",
  "full_moon", "waning_gibbous", "last_quarter", "waning_crescent"
};

class MoonSensor : public text_sensor::TextSensor, public PollingComponent {
 public:
  void set_time(time::RealTimeClock *time) { this->time_ = time; }

  void update() override {
    if (this->time_ == nullptr || !this->time_->now().is_valid()) {
      this->publish_state(MOON_KEYS[0]);
      return;
    }

    time_t now_ts = this->time_->now().timestamp;
    const time_t new_moon_ref = 947182440; 
    const double lunar_cycle = 2551442.87232;

    if (now_ts < new_moon_ref) {
      this->publish_state(MOON_KEYS[0]);
      return;
    }

    const double diff_seconds = now_ts - new_moon_ref;
    const double cycle_position = std::fmod(diff_seconds / lunar_cycle, 1.0);

    static const double phase_limits[8] = {
      0.03, 0.22, 0.28, 0.47, 0.53, 0.72, 0.78, 0.97
    };
    int phase_idx = 1;
    for (int i = 0; i < 8; i++) {
      if (cycle_position < phase_limits[i]) {
        phase_idx = i + 1;
        break;
      }
    }

    this->publish_state(MOON_KEYS[phase_idx]);
  }

 protected:
  time::RealTimeClock *time_{nullptr};
};

}  // namespace my_moon
}  // namespace esphome
