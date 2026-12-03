# Home Assistant: Spoolman-Package

Die Datei [`cfs_rfid.yaml`](cfs_rfid.yaml) stellt die Spoolman-REST-Befehle und die Helfer für den Schutz vor doppelten Verbrauchsbuchungen bereit.

## Inhalt

- `rest_command.cfs_rfid_spoolman_get_spool`: Spool-Datensatz anhand der Spool-ID aus Spoolman lesen (wird für den Filamentwechsel-Abgleich verwendet).
- `rest_command.cfs_rfid_spoolman_use_length`: Filamentverbrauch in Millimetern über die Spoolman-API buchen.
- `input_text.cfs_rfid_last_usage_filename`: Dateiname der letzten erfolgreich verbuchten G-code-Datei.
- `input_datetime.cfs_rfid_last_usage_time`: Zeitpunkt der letzten erfolgreichen Verbrauchsbuchung.

## Installation

1. `cfs_rfid.yaml` nach `<HA-Konfiguration>/packages/cfs_rfid.yaml` kopieren.
2. Sicherstellen, dass Packages in der `configuration.yaml` eingebunden sind:

   ```yaml
   homeassistant:
     packages: !include_dir_named packages
   ```

   Ist bereits ein `homeassistant:`-Abschnitt vorhanden, den Eintrag dort ergänzen und keinen zweiten Abschnitt anlegen. Bestehende Package-Einbindungen nicht überschreiben.

3. Die Spoolman-Basisadresse in beiden REST-Befehlen anpassen. Standardmäßig wird `http://jarvis:8000` verwendet.
4. Home Assistant Konfiguration prüfen und neu starten.

## Verwendende Automationen

- [CFS-/Spoolman-Abgleich](../automation/creality_cfs_rfid_spoolman_check.yaml): prüft nach einem erkannten Filamentwechsel Spool-ID, Filamentprofil und Farbe. Die Automation ändert keine Spoolman-Daten.
- [Verbrauchsbuchung](../automation/creality_cfs_rfid_spoolman_usage.yaml): meldet nach Druckende die verbrauchte Länge anhand der frisch gelesenen RFID-Spool-ID und unterdrückt doppelte Abschlussmeldungen derselben Datei innerhalb von 180 Sekunden.

Die Automationen werden separat über **Einstellungen → Automationen & Szenen** als einzelne YAML-Automationen angelegt. Details stehen in der [Home-Assistant-Installationsanleitung](../README.md).
