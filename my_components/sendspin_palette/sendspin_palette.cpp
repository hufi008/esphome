#include "sendspin_palette.h"

#if defined(USE_ESP32) && defined(USE_SENDSPIN_COLOR)

#include <sendspin/color_role.h>

namespace esphome::sendspin_ {

static std::optional<Color> to_esphome_color(const std::optional<sendspin::RgbColor> &value) {
  if (!value.has_value()) {
    return std::nullopt;
  }

  const auto &rgb = value.value();
  return Color(rgb[0], rgb[1], rgb[2]);
}

void SendspinPalette::setup() {
  this->parent_->add_color_update_callback(
      [this](const sendspin::ServerColorStateObject &palette) {
        this->update_palette_(palette);
      });
  this->parent_->add_color_clear_callback([this]() {
    this->clear_palette_();
  });
}

void SendspinPalette::update_palette_(const sendspin::ServerColorStateObject &palette) {
  // Replace all six values before notifying consumers, so callbacks see one coherent snapshot.
  this->primary_ = to_esphome_color(palette.primary);
  this->accent_ = to_esphome_color(palette.accent);
  this->background_dark_ = to_esphome_color(palette.background_dark);
  this->background_light_ = to_esphome_color(palette.background_light);
  this->on_dark_ = to_esphome_color(palette.on_dark);
  this->on_light_ = to_esphome_color(palette.on_light);

  if (this->primary_.has_value()) {
    this->primary_callbacks_.call(this->primary_.value());
  }
  if (this->accent_.has_value()) {
    this->accent_callbacks_.call(this->accent_.value());
  }
  if (this->background_dark_.has_value()) {
    this->background_dark_callbacks_.call(this->background_dark_.value());
  }
  if (this->background_light_.has_value()) {
    this->background_light_callbacks_.call(this->background_light_.value());
  }
  if (this->on_dark_.has_value()) {
    this->on_dark_callbacks_.call(this->on_dark_.value());
  }
  if (this->on_light_.has_value()) {
    this->on_light_callbacks_.call(this->on_light_.value());
  }

  this->palette_callbacks_.call();
}

void SendspinPalette::clear_palette_() {
  this->primary_.reset();
  this->accent_.reset();
  this->background_dark_.reset();
  this->background_light_.reset();
  this->on_dark_.reset();
  this->on_light_.reset();
  this->clear_callbacks_.call();
}

void SendspinPalette::dump_config() {
  ESP_LOGCONFIG("sendspin.palette", "Sendspin color palette");
}

}  // namespace esphome::sendspin_

#endif  // USE_ESP32 && USE_SENDSPIN_COLOR
