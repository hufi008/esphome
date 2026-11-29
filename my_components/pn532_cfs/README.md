# PN532 CFS component

This is the active, single-folder ESPHome component combining the upstream PN532 core and its PN532 I2C transport.

The untouched source baseline is preserved under `upstream/`. Active source files are copied from ESPHome `2026.10.2`; mechanical integration changes are marked with `HUFI`.

No CFS-specific tag authentication, encryption, or data-format behavior has been added in this integration step. Those changes will be introduced separately and marked with `HUFI`.
