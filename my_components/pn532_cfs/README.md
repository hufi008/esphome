# PN532 CFS component

This is the active, single-folder ESPHome component combining the upstream PN532 core and its PN532 I2C transport.

The untouched source baseline is preserved under `upstream/`. Active source files are based on ESPHome `2026.10.2`; mechanical integration and CFS-specific changes are marked with `HUFI`.

## CFS read support

The component adds read-only Creality CFS MIFARE Classic support in `pn532_cfs.cpp`:

- UID-derived sector-1 Key A, using the algorithm from DnG-Crafts/K2-RFID `Utils.createKey()`.
- Detection of encrypted versus plaintext sector 1 by trying the derived key and then the MIFARE default key.
- Read blocks 4–6 (sector 1) and 8–10 (sector 2); sector 2 uses the MIFARE default key.
- AES-128/ECB decryption of sector 1 for encrypted tags, matching DnG-Crafts/K2-RFID `Utils.cipherData()`.
- Debug output for authentication decisions, each raw block, and both 48-byte payload halves.

No CFS write support is implemented. Non-CFS MIFARE Classic tags fall back to the original upstream NDEF reader. The original PN532 detection, I2C transport, and NDEF handling remain the baseline.

Reference implementation: [DnG-Crafts/K2-RFID](https://github.com/DnG-Crafts/K2-RFID), commit `7101bac4499a76e64b39460b63a8c3f446e5c127`, Android `Utils.java` (`createKey`, `cipherData`) and `MainActivity.java` (`ReadTag`).

The component has not yet been compiled or hardware-tested with the CFS-specific reader. The first test should capture the `pn532_cfs` debug messages for a known CFS tag and verify the 96-byte payload.
