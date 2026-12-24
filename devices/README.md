# Gerätekonfigurationen

Dieses Verzeichnis enthält die Konfigurationen konkreter ESPHome-Geräte. Eine Gerätekonfiguration beschreibt insbesondere Geräteidentität, Board, Pinbelegung, Substitutionen, lokale Einstellungen und die eingebundenen Packages.

Die Projektlogik liegt in den jeweiligen Projektverzeichnissen; gemeinsam verwendete Bausteine liegen in `common/`.

## Projektzuordnung

| Geräte-/Konfigurationsdateien | Projekt |
|---|---|
| `musicbox_*.yaml`, `musicbox_IB*.yaml` | [MusicBox](../musicbox/README.md) |
| `akkubox_*.yaml` | [Akkubox](../akkubox/README.md) |
| `spoolman_scale.yaml` | [Spoolman-Waage](../spoolman_scale/README.md) |
| `rfid_cfs.yaml` | [RFID CFS Writer](../rfid_cfs/README.md) |
| `voice_satellite_*.yaml` | [Voice Satellite](../voice_satellite/README.md) |
| `Saurons Eye *.yaml` | [Saurons Eye](../saurons_eye/README.md) |

Weitere Dateien können Testgeräte, Lautsprecher, LED-Strips oder temporäre Experimente enthalten. Nicht jede Datei ist ein eigenständiges Projekt.

## Lokale Einstellungen

Lokale Secrets und gerätespezifische Build-Verzeichnisse können von Rechner zu Rechner unterschiedlich sein. Absolute lokale Pfade dürfen nicht unbedacht entfernt oder auf andere Entwickler übertragen werden. Zugangsdaten gehören nicht in versionierte YAML-Dateien.

Vor Änderungen an einer Gerätekonfiguration deren Kommentare und tatsächliche Hardware prüfen. Ähnliche Gerätenamen bedeuten nicht automatisch gleiche Pinbelegung oder Ausstattung.
