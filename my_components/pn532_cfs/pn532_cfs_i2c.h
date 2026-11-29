#pragma once

#include "esphome/core/component.h"
#include "esphome/components/pn532_cfs/pn532.h"  // HUFI: PN532 core is bundled in this component
#include "esphome/components/i2c/i2c.h"

#include <span>

namespace esphome::pn532_cfs_i2c {

// HUFI: Expose the standalone AES diagnostic to the component config logger.
void log_aes_test_vector();

// HUFI: Component-specific transport type; protocol implementation remains upstream-based.

class PN532CFSI2C final : public pn532::PN532, public i2c::I2CDevice {
 public:
  void dump_config() override;

 protected:
  // HUFI: Read CFS sectors first; fall back to the unchanged upstream NDEF reader for other Classic tags.
  std::unique_ptr<nfc::NfcTag> read_mifare_classic_tag_(nfc::NfcTagUid &uid) override;

  bool is_read_ready() override;
  bool write_data(std::span<const uint8_t> data) override;
  bool read_data(pn532::PN532Frame &data, size_t len) override;
  bool read_response(uint8_t command, pn532::PN532Frame &data) override;
  uint8_t read_response_length_();
};

}  // namespace esphome::pn532_cfs_i2c
