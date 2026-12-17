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
  this->parent_->add_color_callback(
      [this](const sendspin::ServerColorStateObject &palette) {
        this->update_palette_(palette);
      });
}

void SendspinPalette::update_palette_(const sendspin::ServerColorStateObject &palette) {
  // Remember which roles were populated before replacing the coherent snapshot.
  const bool had_primary = this->primary_.has_value();
  const bool had_accent = this->accent_.has_value();
  const bool had_background_dark = this->background_dark_.has_value();
  const bool had_background_light = this->background_light_.has_value();
  const bool had_on_dark = this->on_dark_.has_value();
  const bool had_on_light = this->on_light_.has_value();
  const bool palette_had_colors =
      had_primary || had_accent || had_background_dark ||
      had_background_light || had_on_dark || had_on_light;

  this->primary_ = to_esphome_color(palette.primary);
  this->accent_ = to_esphome_color(palette.accent);
  this->background_dark_ = to_esphome_color(palette.background_dark);
  this->background_light_ = to_esphome_color(palette.background_light);
  this->on_dark_ = to_esphome_color(palette.on_dark);
  this->on_light_ = to_esphome_color(palette.on_light);

  if (this->primary_.has_value()) {
    this->primary_callbacks_.call(this->primary_.value());
  }
  if (!this->primary_.has_value() && had_primary) {
    this->primary_clear_callbacks_.call();
  }
  if (this->accent_.has_value()) {
    this->accent_callbacks_.call(this->accent_.value());
  }
  if (!this->accent_.has_value() && had_accent) {
    this->accent_clear_callbacks_.call();
  }
  if (this->background_dark_.has_value()) {
    this->background_dark_callbacks_.call(this->background_dark_.value());
  }
  if (!this->background_dark_.has_value() && had_background_dark) {
    this->background_dark_clear_callbacks_.call();
  }
  if (this->background_light_.has_value()) {
    this->background_light_callbacks_.call(this->background_light_.value());
  }
  if (!this->background_light_.has_value() && had_background_light) {
    this->background_light_clear_callbacks_.call();
  }
  if (this->on_dark_.has_value()) {
    this->on_dark_callbacks_.call(this->on_dark_.value());
  }
  if (!this->on_dark_.has_value() && had_on_dark) {
    this->on_dark_clear_callbacks_.call();
  }
  if (this->on_light_.has_value()) {
    this->on_light_callbacks_.call(this->on_light_.value());
  }
  if (!this->on_light_.has_value() && had_on_light) {
    this->on_light_clear_callbacks_.call();
  }

  const bool palette_is_empty =
      !this->primary_.has_value() && !this->accent_.has_value() &&
      !this->background_dark_.has_value() && !this->background_light_.has_value() &&
      !this->on_dark_.has_value() && !this->on_light_.has_value();
  if (palette_is_empty && palette_had_colors) {
    this->clear_callbacks_.call();
  }

  this->palette_callbacks_.call();
}

void SendspinPalette::dump_config() {
  ESP_LOGCONFIG("sendspin.palette", "Sendspin color palette");
}

}  // namespace esphome::sendspin_

#endif  // USE_ESP32 && USE_SENDSPIN_COLOR
