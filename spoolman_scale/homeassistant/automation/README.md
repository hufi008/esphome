# Home-Assistant-Automationen: CFS und Spoolman

Die beiden Automationen ergänzen die Custom Component `cfs_rfid` und das Package `cfs_rfid.yaml`. Sie werden in Home Assistant als zwei eigenständige Automationen angelegt.

## Installation

Für jede YAML-Datei:

1. **Einstellungen → Automationen & Szenen** öffnen.
2. **Automation erstellen** auswählen.
3. **Als YAML bearbeiten** öffnen.
4. Den vollständigen Inhalt der gewünschten Datei in den Editor kopieren.
5. Speichern und aktivieren.

Jede Datei enthält genau eine Automation als YAML-Mapping. Beim Einfügen in den Editor keinen zusätzlichen Listenstrich vor `alias:` setzen.

Voraussetzungen und Entity-IDs sind in der [zentralen Installationsanleitung](../README.md) beschrieben.

## RFID-Abgleich und automatische Slot-Zuordnung

[`creality_cfs_rfid_spoolman_check.yaml`](creality_cfs_rfid_spoolman_check.yaml)

Die Automation reagiert auf einen echten Filamentwechsel, bei dem der Filament-Sensor von `unknown` auf einen gültigen Filamentnamen wechselt. Ein normaler Druckerstart (`unavailable` → Filamentname) und reine Attributänderungen sollen dadurch keinen Abgleich auslösen.

Anschließend wird der RFID-Datensatz frisch über `creality_cfs.refresh_rfid` aus dem CFS gelesen. Aus den RFID-Daten wird die Spoolman-SerialNumber extrahiert und der zugehörige Spool-Datensatz abgerufen.

Die Automation protokolliert die ausgelesenen RFID-/Spoolman-Informationen. Eine ungültige oder archivierte Spule wird nicht automatisch zugeordnet. Bei einer gültigen Spule wird die passende SpoolmanSync-Zuordnung für den betroffenen CFS-Slot aktualisiert. Die Automation ist damit nicht rein lesend.

## Verbrauchsbuchung nach Druckende

[`creality_cfs_rfid_spoolman_usage.yaml`](creality_cfs_rfid_spoolman_usage.yaml)

Bei einem neuen Druckstart (`processing`) werden die Merker für die letzte Verbrauchsbuchung zurückgesetzt. Bei `printing` → `completed` wird der aktive CFS-Slot ermittelt und dessen RFID frisch ausgelesen.

Bei gültiger RFID-ID und positivem Verbrauch wird die Länge an die zugehörige Spoolman-Spule gemeldet. Die vom Drucker gelieferte Länge in Zentimetern wird in Millimeter umgerechnet. Doppelte Abschlussmeldungen derselben Datei innerhalb von 180 Sekunden werden unterdrückt. Die Merker werden erst nach erfolgreicher Spoolman-Antwort aktualisiert.

## Protokollierung und Fehlersuche

Beide Automationen verwenden den Logger `creality.spoolman`. Für die Ablaufanalyse in Home Assistant den jeweiligen Automation-Trace öffnen. Bei einem fehlgeschlagenen RFID-Abruf zusätzlich den Fehler des Dienstes `creality_cfs.refresh_rfid` prüfen.
