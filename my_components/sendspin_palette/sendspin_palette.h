#pragma once

#include "esphome/core/defines.h"

#if defined(USE_ESP32) && defined(USE_SENDSPIN_COLOR)

#include "esphome/components/sendspin/sendspin_hub.h"
#include "esphome/core/color.h"

#include <optional>

namespace esphome::sendspin_ {

/// Holds the latest Sendspin palette as one atomic snapshot.
///
/// Missing colors remain empty; they are never substituted with a default color.
class SendspinPalette : public Component, public Parented<SendspinHub> {
 public:
  void setup() override;
  void dump_config() override;

  const std::optional<Color> &primary() const { return this->primary_; }
  const std::optional<Color> &accent() const { return this->accent_; }
  const std::optional<Color> &background_dark() const { return this->background_dark_; }
  const std::optional<Color> &background_light() const { return this->background_light_; }
  const std::optional<Color> &on_dark() const { return this->on_dark_; }
  const std::optional<Color> &on_light() const { return this->on_light_; }

  void add_on_palette_callback(std::function<void()> &&callback) {
    this->palette_callbacks_.add(std::move(callback));
  }
  void add_on_clear_callback(std::function<void()> &&callback) {
    this->clear_callbacks_.add(std::move(callback));
  }
  void add_on_primary_callback(std::function<void(const Color &)> &&callback) {
    this->primary_callbacks_.add(std::move(callback));
  }
  void add_on_primary_clear_callback(std::function<void()> &&callback) {
    this->primary_clear_callbacks_.add(std::move(callback));
  }
  void add_on_accent_callback(std::function<void(const Color &)> &&callback) {
    this->accent_callbacks_.add(std::move(callback));
  }
  void add_on_accent_clear_callback(std::function<void()> &&callback) {
    this->accent_clear_callbacks_.add(std::move(callback));
  }
  void add_on_background_dark_callback(std::function<void(const Color &)> &&callback) {
    this->background_dark_callbacks_.add(std::move(callback));
  }
  void add_on_background_dark_clear_callback(std::function<void()> &&callback) {
    this->background_dark_clear_callbacks_.add(std::move(callback));
  }
  void add_on_background_light_callback(std::function<void(const Color &)> &&callback) {
    this->background_light_callbacks_.add(std::move(callback));
  }
  void add_on_background_light_clear_callback(std::function<void()> &&callback) {
    this->background_light_clear_callbacks_.add(std::move(callback));
  }
  void add_on_dark_callback(std::function<void(const Color &)> &&callback) {
    this->on_dark_callbacks_.add(std::move(callback));
  }
  void add_on_dark_clear_callback(std::function<void()> &&callback) {
    this->on_dark_clear_callbacks_.add(std::move(callback));
  }
  void add_on_light_callback(std::function<void(const Color &)> &&callback) {
    this->on_light_callbacks_.add(std::move(callback));
  }
  void add_on_light_clear_callback(std::function<void()> &&callback) {
    this->on_light_clear_callbacks_.add(std::move(callback));
  }

 protected:
  void update_palette_(const sendspin::ServerColorStateObject &palette);

  std::optional<Color> primary_;
  std::optional<Color> accent_;
  std::optional<Color> background_dark_;
  std::optional<Color> background_light_;
  std::optional<Color> on_dark_;
  std::optional<Color> on_light_;

  CallbackManager<void()> palette_callbacks_;
  CallbackManager<void()> clear_callbacks_;
  CallbackManager<void(const Color &)> primary_callbacks_;
  CallbackManager<void()> primary_clear_callbacks_;
  CallbackManager<void(const Color &)> accent_callbacks_;
  CallbackManager<void()> accent_clear_callbacks_;
  CallbackManager<void(const Color &)> background_dark_callbacks_;
  CallbackManager<void()> background_dark_clear_callbacks_;
  CallbackManager<void(const Color &)> background_light_callbacks_;
  CallbackManager<void()> background_light_clear_callbacks_;
  CallbackManager<void(const Color &)> on_dark_callbacks_;
  CallbackManager<void()> on_dark_clear_callbacks_;
  CallbackManager<void(const Color &)> on_light_callbacks_;
  CallbackManager<void()> on_light_clear_callbacks_;
};

}  // namespace esphome::sendspin_

#endif  // USE_ESP32 && USE_SENDSPIN_COLOR
