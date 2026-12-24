# Home Assistant: Spoolman-Package

Die Datei [`cfs_rfid.yaml`](cfs_rfid.yaml) stellt REST-Befehle für Spoolman und Helfer zur Verbrauchsverbuchung bereit. Sie wird als Home-Assistant-Package eingebunden.

## Inhalt

### REST-Befehle

- `cfs_rfid_spoolman_get_spool`: einzelnen Spool-Datensatz anhand der Spool-ID abrufen.
- `cfs_rfid_spoolman_get_spools`: Spool-Liste abrufen; wird für die automatische Slot-Zuordnung verwendet.
- `cfs_rfid_spoolman_update_extra`: das `extra`-Objekt eines Spools aktualisieren, wobei vorhandene benutzerdefinierte Felder erhalten bleiben müssen.
- `cfs_rfid_spoolman_use_length`: Filamentverbrauch in Millimetern an Spoolman melden.

### Helfer

- `input_text.cfs_rfid_last_usage_filename`: Dateiname der letzten erfolgreich verbuchten Druckdatei.
- `input_datetime.cfs_rfid_last_usage_time`: Zeitpunkt der letzten erfolgreichen Verbrauchsbuchung.

Die Helfer schützen die Verbrauchsbuchung vor doppelten Abschlussmeldungen.

## Installation

1. `cfs_rfid.yaml` nach `<HA-Konfiguration>/packages/cfs_rfid.yaml` kopieren.
2. Sicherstellen, dass Packages in der `configuration.yaml` eingebunden sind:

   ```yaml
   homeassistant:
     packages: !include_dir_named packages
   ```

   Ist bereits ein `homeassistant:`-Abschnitt vorhanden, den Eintrag dort ergänzen und keinen zweiten Abschnitt anlegen.
3. Die Spoolman-Basisadresse in allen REST-Befehlen an die eigene Installation anpassen. Im aktuellen Repository ist `http://jarvis:8000` eingetragen.
4. Home-Assistant-Konfiguration prüfen und neu laden bzw. neu starten.

## Verwendende Automationen

- [CFS-RFID-Abgleich und AutoSelect](../automation/creality_cfs_rfid_spoolman_check.yaml): reagiert auf einen erkannten Filamentwechsel, liest die RFID-Daten frisch aus dem CFS, prüft den Spoolman-Datensatz und ordnet eine gültige, nicht archivierte Spule dem betreffenden SpoolmanSync-Slot zu.
- [Verbrauchsbuchung](../automation/creality_cfs_rfid_spoolman_usage.yaml): liest nach Druckende die RFID des aktiven Slots frisch aus und meldet den Verbrauch an Spoolman. Doppelte Abschlussmeldungen derselben Datei innerhalb von 180 Sekunden werden unterdrückt.

Die Automationen werden separat in Home Assistant als einzelne YAML-Automationen angelegt. Details und Voraussetzungen stehen in der [zentralen Home-Assistant-Anleitung](../README.md).
