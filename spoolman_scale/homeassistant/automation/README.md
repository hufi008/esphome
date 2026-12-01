# Home-Assistant-Automationen: CFS und Spoolman

Diese beiden Automationen ergänzen die Custom Component `cfs_rfid` und das Package `cfs_rfid.yaml`. Sie werden in Home Assistant als zwei eigenständige Automationen angelegt.

## Installation

Für jede YAML-Datei:

1. **Einstellungen → Automationen & Szenen** öffnen.
2. **Automation erstellen** auswählen.
3. Im Menü **Als YAML bearbeiten** öffnen.
4. Den vollständigen Inhalt der gewünschten Datei in den Editor kopieren.
5. Speichern und aktivieren.

Jede Datei enthält genau eine Automation als YAML-Mapping. Beim Einfügen in den Editor keinen zusätzlichen Listenstrich (`-`) vor `alias:` setzen.

Die Automationen benötigen:
- die vier Filament- und vier Farb-Sensoren von CFS Box 1 aus der vorhandenen Druckerintegration,
- `sensor.k2plus_e3ba_active_filament_slot`,
- `sensor.k2plus_e3ba_print_status`,
- `sensor.k2plus_e3ba_used_material_length`,
- die Custom Component mit dem Dienst `creality_cfs.refresh_rfid`,
- das Package mit den Spoolman-REST-Befehlen.

## CFS-/Spoolman-Abgleich

[`creality_cfs_rfid_spoolman_check.yaml`](creality_cfs_rfid_spoolman_check.yaml)

Die Automation reagiert auf Zustandsänderungen der vier Filament-Sensoren. Sie führt den Abgleich nur aus, wenn der vorherige Zustand `unknown` und der neue Zustand ein Filamentname ist. Damit werden Attributänderungen und der normale Druckerstart (`unavailable` → Filamentname) nicht als Filamentwechsel behandelt.

Sie liest anschließend die RFID-Daten frisch vom CFS und vergleicht die Spool-ID, das normalisierte Filamentprofil und die Farbe mit dem Spoolman-Datensatz. Es werden keine Daten in Spoolman geändert.

## Verbrauchsbuchung nach Druckende

[`creality_cfs_rfid_spoolman_usage.yaml`](creality_cfs_rfid_spoolman_usage.yaml)

Die Automation reagiert auf `printing` → `completed`, liest den aktiven Slot und ruft die RFID-Daten direkt vom CFS ab. Nur bei gültiger RFID, erfolgreichem Spoolman-Abgleich von Filamentprofil und Farbe sowie positivem Verbrauch wird die Länge gebucht. Die Creality-Länge in Zentimetern wird vor dem API-Aufruf in Millimeter umgerechnet.

Die Drucksession wird im Package-Helfer `input_text.creality_spoolman_last_print_id` markiert, damit dieselbe Session nicht erneut verarbeitet wird.

## Protokollierung und Fehlersuche

Beide Automationen protokollieren unter dem Logger `creality.spoolman`. Für die Ablaufanalyse in Home Assistant den jeweiligen Trace der Automation öffnen. Bei einem fehlgeschlagenen RFID-Abruf ist zusätzlich der Fehler des Dienstes `creality_cfs.refresh_rfid` relevant.
