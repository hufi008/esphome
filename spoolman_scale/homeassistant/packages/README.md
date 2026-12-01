# Home Assistant: Spoolman-Package

Die Datei [`cfs_rfid.yaml`](cfs_rfid.yaml) stellt die Spoolman-REST-Befehle und den Helfer bereit, die von den beiden CFS-/Spoolman-Automationen verwendet werden.

## Inhalt

- `rest_command.cfs_rfid_spoolman_get_spool`: Spool-Datensatz anhand der Spool-ID aus Spoolman lesen.
- `rest_command.cfs_rfid_spoolman_use_length`: Filamentverbrauch in Millimetern über die Spoolman-API buchen.
- `input_text.creality_spoolman_last_print_id`: zuletzt verarbeitete Drucksession speichern.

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

Der Session-Helfer wird durch das Package erzeugt. Er muss nicht separat in der UI angelegt werden.

## Verwendende Automationen

- [CFS-/Spoolman-Abgleich](../automation/creality_cfs_rfid_spoolman_check.yaml): prüft nach einem erkannten Filamentwechsel Spool-ID, Filamentprofil und Farbe. Die Automation ändert keine Spoolman-Daten.
- [Verbrauchsbuchung](../automation/creality_cfs_rfid_spoolman_usage.yaml): meldet nach Druckende die verbrauchte Länge, sofern RFID, Spoolman-Datensatz, Filamentprofil und Farbe übereinstimmen.

Die Automationen werden separat über **Einstellungen → Automationen & Szenen** als einzelne YAML-Automationen angelegt. Details stehen in der [Home-Assistant-Installationsanleitung](../README.md).
