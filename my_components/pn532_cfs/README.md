# PN532 CFS component

This is the active, single-folder ESPHome component combining the upstream PN532 core and its PN532 I2C transport with Creality CFS-specific MIFARE Classic support.

The untouched source baseline is preserved under `upstream/`. Active source files are based on ESPHome `2026.10.2`; mechanical integration and CFS-specific changes are marked with `HUFI`.

## CFS read support

The component reads Creality CFS MIFARE Classic tags:

- UID-derived sector-1 Key A, using the algorithm from DnG-Crafts/K2-RFID `Utils.createKey()`.
- Detection of encrypted versus plaintext sector 1 by trying the derived key and then the MIFARE default key.
- Read blocks 4–6 (sector 1) and 8–10 (sector 2); sector 2 uses the MIFARE default key.
- AES-128/ECB decryption of sector 1 for encrypted tags, matching DnG-Crafts/K2-RFID `Utils.cipherData()`.
- Decoding of vendor, material, color, material length and serial-number fields.
- Debug output for authentication decisions, raw blocks and decoded fields.

## CFS write support

The component also supports changing the six-character CFS serial number:

- The currently selected, successfully read CFS tag is required.
- The complete 48-byte sector-1 record is read before modification.
- Only the serial-number field (bytes 28–33) is changed; the other fields are preserved.
- The data is encrypted when required, written back and read again for verification.

This is deliberately not a general-purpose CFS tag editor: the implemented write operation changes the serial number only.

Non-CFS MIFARE Classic tags retain the upstream NDEF handling. The original PN532 detection, I2C transport and NDEF support remain the baseline.

## Hardware status

The component is deployed and in active use in the Spoolman-Waage. Its PN532/CFS read path and serial-number write path are used by the running device. The component is therefore not an untested prototype.

The separate RFID CFS Writer configuration in `devices/rfid_cfs.yaml` also uses this component through its `write_filament_tag` API service.

## Reference implementation

[DnG-Crafts/K2-RFID](https://github.com/DnG-Crafts/K2-RFID), commit `7101bac4499a76e64b39460b63a8c3f446e5c127`, Android `Utils.java` (`createKey`, `cipherData`) and `MainActivity.java` (`ReadTag`).
