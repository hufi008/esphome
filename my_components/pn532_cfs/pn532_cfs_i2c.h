#pragma once

#include "esphome/core/component.h"
#include "esphome/components/pn532_cfs/pn532.h"  // HUFI: PN532 core is bundled in this component
#include "esphome/components/i2c/i2c.h"

#include <array>
#include <cstdint>
#include <span>
#include <string>

namespace esphome::pn532_cfs_i2c {

// HUFI: Complete plaintext representation of the 48-byte CFS sector-1 payload.
// HUFI: The one-byte prefixes are separate because they overlap the stored identifiers:
// HUFI: filament_id_stored = filament_id_prefix + material_id; color = color_prefix + color.
struct CfsData {
  std::array<char, 5> format{};
  std::array<char, 4> vendor_id{};
  std::array<char, 2> batch{};
  char filament_id_prefix{};
  std::array<char, 5> material_id{};
  char color_prefix{};
  std::array<char, 6> color{};
  std::array<char, 4> material_length{};
  std::array<char, 6> serial_number{};
  std::array<uint8_t, 14> reserved{};
};

// HUFI: Bidirectional conversion of the complete plaintext sector-1 payload.
CfsData decode_cfs_data(const std::array<uint8_t, 48> &raw);
std::array<uint8_t, 48> encode_cfs_data(const CfsData &data);
CfsData create_default_cfs_data();

// HUFI: Expose the standalone AES diagnostic to the component config logger.
void log_aes_test_vector();

// HUFI: Component-specific transport type; protocol implementation remains upstream-based.

class PN532CFSI2C final : public pn532::PN532, public i2c::I2CDevice {
 public:
  void dump_config() override;

  // HUFI: Write only the six-character serial field in the existing CFS sector-1 record.
  bool write_serial_number(const std::string &serial);
  void clear_cfs_tag();

  // HUFI: Make decoded CFS metadata available to the project-level Spoolman lookup.
  const std::string &get_cfs_vendor_id() const { return cfs_vendor_id_; }
  const std::string &get_cfs_material_id() const { return cfs_material_id_; }
  const std::string &get_cfs_color() const { return cfs_color_; }
  const std::string &get_cfs_material_length() const { return cfs_material_length_; }
  const std::string &get_cfs_serial_number() const { return cfs_serial_number_; }

 protected:
  // HUFI: Last successfully decoded CFS sector-1 metadata; cleared for every new tag.
  std::string cfs_vendor_id_;
  std::string cfs_material_id_;
  std::string cfs_color_;
  std::string cfs_material_length_;
  std::string cfs_serial_number_;
  nfc::NfcTagUid cfs_uid_;
  bool cfs_sector_1_encrypted_{false};

  // HUFI: Read CFS sectors first; fall back to the unchanged upstream NDEF reader for other Classic tags.
  std::unique_ptr<nfc::NfcTag> read_mifare_classic_tag_(nfc::NfcTagUid &uid) override;

  bool is_read_ready() override;
  bool write_data(std::span<const uint8_t> data) override;
  bool read_data(pn532::PN532Frame &data, size_t len) override;
  bool read_response(uint8_t command, pn532::PN532Frame &data) override;
  uint8_t read_response_length_();
};

}  // namespace esphome::pn532_cfs_i2c
