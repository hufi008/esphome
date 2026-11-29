// HUFI: Read-only Creality CFS MIFARE Classic support.
// Based on DnG-Crafts/K2-RFID Utils.createKey(), Utils.cipherData() and MainActivity.ReadTag().

#include "pn532_cfs_i2c.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <string>

#include "esphome/core/log.h"
#include "mbedtls/aes.h"

namespace esphome::pn532_cfs_i2c {

static const char *const TAG = "pn532_cfs";

// HUFI: DnG Utils.createKey() AES key (AES-128/ECB/NoPadding).
static constexpr std::array<uint8_t, 16> CFS_UID_AES_KEY = {
    113, 51, 98, 117, 94, 116, 49, 110, 113, 102, 90, 40, 112, 102, 36, 49};

// HUFI: DnG Utils.cipherData() AES key used for sector-1 payload encryption.
static constexpr std::array<uint8_t, 16> CFS_DATA_AES_KEY = {
    72, 64, 67, 70, 107, 82, 110, 122, 64, 75, 65, 116, 66, 74, 112, 50};

// HUFI: Fixed diagnostic vector to compare mbedTLS against the Android AES/ECB/NoPadding reference.
// HUFI: UID 56:E6:A1:DC is repeated four times, matching Utils.createKey().
void log_aes_test_vector() {
  constexpr std::array<uint8_t, 4> test_uid = {0x56, 0xE6, 0xA1, 0xDC};
  std::array<uint8_t, 16> input{};
  std::array<uint8_t, 16> encrypted{};
  for (size_t i = 0; i < input.size(); i++) {
    input[i] = test_uid[i % test_uid.size()];
  }

  mbedtls_aes_context aes;
  mbedtls_aes_init(&aes);
  int result = mbedtls_aes_setkey_enc(&aes, CFS_UID_AES_KEY.data(), 128);
  if (result == 0) {
    result = mbedtls_aes_crypt_ecb(&aes, MBEDTLS_AES_ENCRYPT, input.data(), encrypted.data());
  }
  mbedtls_aes_free(&aes);

  if (result != 0) {
    ESP_LOGE(TAG, "AES self-test failed (%d)", result);
    return;
  }

  ESP_LOGI(TAG, "AES self-test UID: 56 E6 A1 DC");
  ESP_LOGI(TAG, "AES self-test input: 56 E6 A1 DC 56 E6 A1 DC 56 E6 A1 DC 56 E6 A1 DC");
  ESP_LOGI(TAG, "AES self-test output: %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X",
           encrypted[0], encrypted[1], encrypted[2], encrypted[3], encrypted[4], encrypted[5], encrypted[6],
           encrypted[7], encrypted[8], encrypted[9], encrypted[10], encrypted[11], encrypted[12], encrypted[13],
           encrypted[14], encrypted[15]);
  ESP_LOGI(TAG, "AES self-test MIFARE Key A candidate: %02X %02X %02X %02X %02X %02X",
           encrypted[0], encrypted[1], encrypted[2], encrypted[3], encrypted[4], encrypted[5]);
}

static bool derive_cfs_key(const nfc::NfcTagUid &uid, std::array<uint8_t, 6> &key) {
  // HUFI: The DnG implementation explicitly supports four-byte UIDs and repeats those bytes four times.
  if (uid.size() != 4) {
    ESP_LOGW(TAG, "CFS key derivation needs a 4-byte UID (got %u bytes)", static_cast<unsigned>(uid.size()));
    return false;
  }

  std::array<uint8_t, 16> input{};
  std::array<uint8_t, 16> encrypted{};
  for (size_t i = 0; i < input.size(); i++) {
    input[i] = uid[i % 4];
  }

  mbedtls_aes_context aes;
  mbedtls_aes_init(&aes);
  int result = mbedtls_aes_setkey_enc(&aes, CFS_UID_AES_KEY.data(), 128);
  if (result == 0) {
    result = mbedtls_aes_crypt_ecb(&aes, MBEDTLS_AES_ENCRYPT, input.data(), encrypted.data());
  }
  mbedtls_aes_free(&aes);

  if (result != 0) {
    ESP_LOGE(TAG, "AES UID key derivation failed (%d)", result);
    return false;
  }

  std::copy_n(encrypted.begin(), key.size(), key.begin());
  // HUFI: Temporary diagnostic: expose the derived Key A to compare it with an independent AES implementation.
  ESP_LOGI(TAG, "Derived sector-1 Key A: %02X %02X %02X %02X %02X %02X", key[0], key[1], key[2],
           key[3], key[4], key[5]);
  return true;
}

static bool decrypt_cfs_sector_1(std::array<uint8_t, 48> &data) {
  mbedtls_aes_context aes;
  mbedtls_aes_init(&aes);
  int result = mbedtls_aes_setkey_dec(&aes, CFS_DATA_AES_KEY.data(), 128);
  for (size_t offset = 0; result == 0 && offset < data.size(); offset += 16) {
    result = mbedtls_aes_crypt_ecb(&aes, MBEDTLS_AES_DECRYPT, data.data() + offset, data.data() + offset);
  }
  mbedtls_aes_free(&aes);
  if (result != 0) {
    ESP_LOGE(TAG, "AES sector-1 decryption failed (%d)", result);
    return false;
  }
  return true;
}


static bool encrypt_cfs_sector_1(std::array<uint8_t, 48> &data) {
  mbedtls_aes_context aes;
  mbedtls_aes_init(&aes);
  int result = mbedtls_aes_setkey_enc(&aes, CFS_DATA_AES_KEY.data(), 128);
  for (size_t offset = 0; result == 0 && offset < data.size(); offset += 16) {
    result = mbedtls_aes_crypt_ecb(&aes, MBEDTLS_AES_ENCRYPT, data.data() + offset, data.data() + offset);
  }
  mbedtls_aes_free(&aes);
  if (result != 0) {
    ESP_LOGE(TAG, "AES sector-1 encryption failed (%d)", result);
    return false;
  }
  return true;
}

static void log_block(uint8_t block, const std::array<uint8_t, 16> &data) {
  char hex[16 * 3 + 1]{};
  size_t pos = 0;
  for (uint8_t value : data) {
    pos += std::snprintf(hex + pos, sizeof(hex) - pos, "%02X ", value);
  }
  ESP_LOGD(TAG, "Block %u: %s", block, hex);
}

// HUFI: Decode the fixed-width sector-1 fields written by DnG WriteSpoolData().
// The printer name/comment lives in sector 2 and is deliberately not interpreted.
static void log_cfs_field(const char *name, const std::array<uint8_t, 48> &data, size_t offset, size_t length) {
  char value[49]{};
  size_t copied = std::min(length, sizeof(value) - 1);
  for (size_t i = 0; i < copied; i++) {
    const uint8_t ch = data[offset + i];
    value[i] = (ch >= 0x20 && ch <= 0x7E) ? static_cast<char>(ch) : '.';
  }
  while (copied > 0 && value[copied - 1] == ' ') {
    value[--copied] = '\0';
  }
  ESP_LOGI(TAG, "CFS %s: '%s'", name, value);
}

// HUFI: Field offsets and widths follow DnG WriteSpoolData(): AB124 + vendor + batch +
// filament ID + color + length + serial + reserve = 48 ASCII bytes.
static void log_cfs_sector_1_fields(const std::array<uint8_t, 48> &data) {
  log_cfs_field("format", data, 0, 5);
  log_cfs_field("vendor_id", data, 5, 4);
  log_cfs_field("batch", data, 9, 2);
  // HUFI: The stored filamentId is "1" + the five-character material ID.
  log_cfs_field("filament_id_stored", data, 11, 6);
  log_cfs_field("material_id", data, 12, 5);
  // HUFI: DnG ReadSpoolData() reads the six hex digits after the leading "0".
  log_cfs_field("color", data, 18, 6);
  log_cfs_field("material_length", data, 24, 4);
  log_cfs_field("serial_number", data, 28, 6);
  log_cfs_field("reserved", data, 34, 14);
}

std::unique_ptr<nfc::NfcTag> PN532CFSI2C::read_mifare_classic_tag_(nfc::NfcTagUid &uid) {
  // HUFI: Never expose metadata from a previously scanned tag after a failed or non-CFS read.
  this->cfs_vendor_id_.clear();
  this->cfs_material_id_.clear();
  this->cfs_color_.clear();
  this->cfs_material_length_.clear();
  this->cfs_uid_.clear();
  this->cfs_sector_1_encrypted_ = false;

  // HUFI: CFS tags use a four-byte UID; leave other Classic tag types on the original NDEF path.
  if (uid.size() != 4) {
    return pn532::PN532::read_mifare_classic_tag_(uid);
  }

  char uid_text[nfc::FORMAT_UID_BUFFER_SIZE];
  ESP_LOGD(TAG, "Checking MIFARE Classic tag %s for CFS data", nfc::format_uid_to(uid_text, uid));

  std::array<uint8_t, 6> derived_key{};
  if (!derive_cfs_key(uid, derived_key)) {
    return pn532::PN532::read_mifare_classic_tag_(uid);
  }

  // HUFI: DnG ReadTag() expects sector 2 (block 8) to use the factory default Key A.
  // This independent probe checks the card/UID/authentication path without relying on AES key derivation.
  const bool sector_2_default_key = this->auth_mifare_classic_block_(uid, 8, nfc::MIFARE_CMD_AUTH_A, nfc::DEFAULT_KEY, false);
  ESP_LOGI(TAG, "Sector-2 default Key A probe (block 8): %s", sector_2_default_key ? "accepted" : "rejected");

  // HUFI: DnG CheckTag() first tries the UID-derived key to detect an encrypted CFS tag.
  bool encrypted = this->auth_mifare_classic_block_(uid, 4, nfc::MIFARE_CMD_AUTH_A, derived_key.data(), false);
  if (encrypted) {
    ESP_LOGD(TAG, "CFS sector 1 authenticated with UID-derived key (encrypted tag)");
  } else {
    ESP_LOGD(TAG, "UID-derived key rejected; trying default Key A for an unencrypted CFS tag");
    if (!this->auth_mifare_classic_block_(uid, 4, nfc::MIFARE_CMD_AUTH_A, nfc::DEFAULT_KEY, false)) {
      ESP_LOGD(TAG, "CFS authentication did not match; using original NDEF reader");
      return pn532::PN532::read_mifare_classic_tag_(uid);
    }
    ESP_LOGD(TAG, "CFS sector 1 authenticated with default Key A (plaintext tag)");
  }

  // HUFI: DnG ReadTag() reads data blocks 4, 5 and 6 (48 bytes), never the sector trailer.
  std::array<uint8_t, 48> sector_1{};
  for (uint8_t i = 0; i < 3; i++) {
    pn532::MifareReadData block{};
    const uint8_t block_number = static_cast<uint8_t>(4 + i);
    if (!this->read_mifare_classic_block_(block_number, block)) {
      ESP_LOGE(TAG, "CFS read failed at sector-1 block %u", block_number);
      return make_unique<nfc::NfcTag>(uid, nfc::MIFARE_CLASSIC);
    }
    std::copy(block.begin(), block.end(), sector_1.begin() + (i * 16));
    log_block(block_number, block);
  }

  // HUFI: DnG ReadTag() authenticates sector 2 with the MIFARE default key and reads blocks 8-10.
  std::array<uint8_t, 48> sector_2{};
  if (!this->auth_mifare_classic_block_(uid, 8, nfc::MIFARE_CMD_AUTH_A, nfc::DEFAULT_KEY, false)) {
    ESP_LOGW(TAG, "CFS sector 2 authentication with default Key A failed");
    return make_unique<nfc::NfcTag>(uid, nfc::MIFARE_CLASSIC);
  }

  for (uint8_t i = 0; i < 3; i++) {
    pn532::MifareReadData block{};
    const uint8_t block_number = static_cast<uint8_t>(8 + i);
    if (!this->read_mifare_classic_block_(block_number, block)) {
      ESP_LOGE(TAG, "CFS read failed at sector-2 block %u", block_number);
      return make_unique<nfc::NfcTag>(uid, nfc::MIFARE_CLASSIC);
    }
    std::copy(block.begin(), block.end(), sector_2.begin() + (i * 16));
    log_block(block_number, block);
  }

  if (encrypted) {
    ESP_LOGD(TAG, "Decrypting CFS sector 1 (AES-128/ECB)");
    if (!decrypt_cfs_sector_1(sector_1)) {
      return make_unique<nfc::NfcTag>(uid, nfc::MIFARE_CLASSIC);
    }
  }

  // HUFI: Decode the 48-byte sector-1 record using the field layout from DnG WriteSpoolData().
  log_cfs_sector_1_fields(sector_1);

  // HUFI: Keep only the three fields needed by the Spoolman-side consistency checks.
  // HUFI: Offsets/widths match the reference reader: material ID [12..16], color [18..23], length [24..27].
  auto read_ascii_field = [&sector_1](size_t offset, size_t length) -> std::string {
    std::string value;
    value.reserve(length);
    for (size_t i = 0; i < length; i++) {
      const uint8_t ch = sector_1[offset + i];
      if (ch < 0x20 || ch > 0x7E) {
        return "";
      }
      value.push_back(static_cast<char>(ch));
    }
    return value;
  };
  // HUFI: Only expose metadata when the record carries the known CFS format marker.
  if (read_ascii_field(0, 5) == "AB124") {
    this->cfs_vendor_id_ = read_ascii_field(5, 4);
    this->cfs_material_id_ = read_ascii_field(12, 5);
    this->cfs_color_ = read_ascii_field(18, 6);
    this->cfs_material_length_ = read_ascii_field(24, 4);
    this->cfs_uid_ = uid;
    this->cfs_sector_1_encrypted_ = encrypted;
  } else {
    ESP_LOGW(TAG, "MIFARE Classic payload has no CFS format marker; metadata comparison skipped");
  }

  // HUFI: DnG WriteSpoolData() appends PrinterType after the 48-byte sector-1 record.
  // HUFI: DnG ReadSpoolData() reads sector-2 bytes 48-95 as printerType and trims whitespace.
  ESP_LOGI(TAG, "CFS printer/comment: '%.*s'",
           static_cast<int>(sector_2.size()), reinterpret_cast<const char *>(sector_2.data()));
  ESP_LOGD(TAG, "CFS sector 2 plaintext: %.*s",
           static_cast<int>(sector_2.size()), reinterpret_cast<const char *>(sector_2.data()));
  ESP_LOGI(TAG, "CFS tag read complete (96 payload bytes, %s)", encrypted ? "encrypted sector 1" : "plaintext");

  return make_unique<nfc::NfcTag>(uid, nfc::MIFARE_CLASSIC);
}


void PN532CFSI2C::clear_cfs_tag() {
  this->cfs_vendor_id_.clear();
  this->cfs_material_id_.clear();
  this->cfs_color_.clear();
  this->cfs_material_length_.clear();
  this->cfs_uid_.clear();
  this->cfs_sector_1_encrypted_ = false;
}

// HUFI: Read-modify-write the complete 48-byte sector-1 record, changing only serial [28..33].
// HUFI: Sector 2 (printer/comment) and both sector trailers are deliberately untouched.
bool PN532CFSI2C::write_serial_number(const std::string &serial) {
  if (serial.size() != 6 || !std::all_of(serial.begin(), serial.end(), [](char ch) { return ch >= '0' && ch <= '9'; })) {
    ESP_LOGE(TAG, "Serial write rejected: expected exactly six decimal digits");
    return false;
  }
  if (this->cfs_uid_.size() != 4) {
    ESP_LOGE(TAG, "Serial write rejected: no valid CFS tag is currently selected");
    return false;
  }

  std::array<uint8_t, 6> derived_key{};
  const uint8_t *key = nfc::DEFAULT_KEY;
  if (this->cfs_sector_1_encrypted_) {
    if (!derive_cfs_key(this->cfs_uid_, derived_key)) {
      return false;
    }
    key = derived_key.data();
  }

  if (!this->auth_mifare_classic_block_(this->cfs_uid_, 4, nfc::MIFARE_CMD_AUTH_A, key, false)) {
    ESP_LOGE(TAG, "Serial write failed: sector-1 authentication rejected");
    return false;
  }

  std::array<uint8_t, 48> sector_1{};
  for (uint8_t i = 0; i < 3; i++) {
    pn532::MifareReadData block{};
    const uint8_t block_number = static_cast<uint8_t>(4 + i);
    if (!this->read_mifare_classic_block_(block_number, block)) {
      ESP_LOGE(TAG, "Serial write aborted: cannot read sector-1 block %u", block_number);
      return false;
    }
    std::copy(block.begin(), block.end(), sector_1.begin() + (i * 16));
  }

  if (this->cfs_sector_1_encrypted_ && !decrypt_cfs_sector_1(sector_1)) {
    return false;
  }
  if (!std::equal(sector_1.begin(), sector_1.begin() + 5, "AB124")) {
    ESP_LOGE(TAG, "Serial write aborted: CFS format marker mismatch");
    return false;
  }

  // HUFI: Change exactly six bytes; every other byte in the 48-byte record remains untouched.
  std::copy(serial.begin(), serial.end(), sector_1.begin() + 28);
  if (this->cfs_sector_1_encrypted_ && !encrypt_cfs_sector_1(sector_1)) {
    return false;
  }

  for (uint8_t i = 0; i < 3; i++) {
    const uint8_t block_number = static_cast<uint8_t>(4 + i);
    const std::span<const uint8_t> block_data(sector_1.data() + (i * 16), 16);
    if (!this->write_mifare_classic_block_(block_number, block_data)) {
      ESP_LOGE(TAG, "Serial write failed at sector-1 block %u", block_number);
      return false;
    }
  }

  // HUFI: Read back all three blocks and verify the serial after decrypting, if required.
  std::array<uint8_t, 48> verify{};
  for (uint8_t i = 0; i < 3; i++) {
    pn532::MifareReadData block{};
    const uint8_t block_number = static_cast<uint8_t>(4 + i);
    if (!this->read_mifare_classic_block_(block_number, block)) {
      ESP_LOGE(TAG, "Serial write verification failed: cannot read block %u", block_number);
      return false;
    }
    std::copy(block.begin(), block.end(), verify.begin() + (i * 16));
  }
  if (this->cfs_sector_1_encrypted_ && !decrypt_cfs_sector_1(verify)) {
    return false;
  }
  if (!std::equal(serial.begin(), serial.end(), verify.begin() + 28)) {
    ESP_LOGE(TAG, "Serial write verification mismatch");
    return false;
  }

  ESP_LOGI(TAG, "CFS serial number successfully written: %s", serial.c_str());
  return true;
}

}  // namespace esphome::pn532_cfs_i2c
