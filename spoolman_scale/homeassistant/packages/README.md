# Home Assistant: Creality → Spoolman

## Datei

`creality_spoolman_usage.yaml` enthält ein vollständiges Home-Assistant-Package mit:

- REST-Aufruf zum Lesen einer Spule in Spoolman
- REST-Aufruf zum Buchen des Verbrauchs in Millimetern
- Automation für den Übergang `printing` → `completed`
- Zuordnung der vier Slots von CFS Box 1 zu den RFID-Sensoren
- Vergleich von Filamentname und Farbe mit dem Spoolman-Datensatz
- Protokollierung über `system_log.write`

## Installation

1. Die Datei `creality_spoolman_usage.yaml` in den Home-Assistant-Konfigurationsordner unter `packages/` kopieren.
2. Falls noch nicht geschehen, Packages in der `configuration.yaml` aktivieren:

   ```yaml
   homeassistant:
     packages: !include_dir_named packages
   ```

3. Home Assistant-Konfiguration prüfen und Home Assistant neu starten.

## Vor dem ersten Druck prüfen

Die Package-Datei verwendet derzeit folgende Annahmen aus der vorhandenen K2-Plus-Konfiguration:

- Spoolman-Basisadresse: `http://jarvis:8000`
- Druckstatus: `sensor.k2plus_e3ba_print_status`
- Aktiver Slot: `sensor.k2plus_e3ba_active_filament_slot`
- RFID: `sensor.cfs_t1_a_rfid` bis `sensor.cfs_t1_d_rfid`
- Filament- und Farb-Entitäten: `sensor.k2plus_e3ba_cfs_box_1_slot_X_filament` und `..._color`

Die Entity-IDs müssen in Home Assistant exakt so vorhanden sein. Falls sie abweichen, die Zuordnung oben in der Automation anpassen.

## RFID-Aufbau

Der Spoolman-Identifier wird aus Zeichen 30–35 (1-basierter Index) des 40-stelligen RFID-Strings gelesen. In Python-/Jinja-Slice-Notation entspricht das `[29:35]`.

## Vergleichsregeln

- Der HA-Filamentname wird ohne Beachtung der Groß-/Kleinschreibung mit `spool.filament.name` verglichen.
- Die Farbe wird nach Entfernen eines optionalen `#` und Umwandlung in Kleinbuchstaben verglichen.
- Nur bei Übereinstimmung beider Werte wird der Verbrauch gebucht.
- Der Verbrauch stammt aus `used_material_mm` des Print-Status-Sensors und wird unverändert als `use_length` (mm) an Spoolman übergeben.

## Protokollierung

Die Automation schreibt Meldungen mit Logger `creality.spoolman` in das Home-Assistant-Systemprotokoll. Detaillierte Einzelschritte sind zusätzlich in den Automations-Traces sichtbar.

**Hinweis:** Das Package wurde in GitHub abgelegt, aber noch nicht gegen die konkrete laufende Home-Assistant-Instanz getestet. Vor produktivem Einsatz zuerst Entity-IDs und Spoolman-Erreichbarkeit prüfen und einen Testdruck mit kleinem Verbrauch kontrollieren.
