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
- `sensor.k2plus_e3ba_current_object` (Dateiname des aktuellen Druckobjekts),
- `sensor.k2plus_e3ba_used_material_length`,
- die Custom Component mit dem Dienst `creality_cfs.refresh_rfid`,
- das Package mit den Spoolman-REST-Befehlen und den beiden Helfern für die Verbuchungssperre.

## CFS-/Spoolman-Abgleich

[`creality_cfs_rfid_spoolman_check.yaml`](creality_cfs_rfid_spoolman_check.yaml)

Die Automation reagiert nur auf einen echten Filamentwechsel: Der Zustand muss von `unknown` auf einen Filamentnamen wechseln. Damit werden Attributänderungen und der normale Druckerstart (`unavailable` → Filamentname) ignoriert.

Sie liest anschließend die RFID-Daten frisch vom CFS und vergleicht die Spool-ID, das normalisierte Filamentprofil und die Farbe mit dem Spoolman-Datensatz. Bei Erfolg erscheint eine kurze Logzeile. Fehler enthalten weiterhin die abweichenden Werte. Es werden keine Daten in Spoolman geändert.

Für den Profilvergleich werden konkrete Creality-Print-Profilnamen auf Hersteller und Materialgruppe normalisiert. Die drei zusätzlich angelegten Profile `SUNLU PLA+`, `SUNLU PETG` und `ELEGOO PLA Wood` werden als `Generic PLA` bzw. `Generic PETG` behandelt. Creality-Standardprofile wie `Hyper PLA`, `Hyper Stardust` oder `CR-PLA` werden der Gruppe `Creality PLA` zugeordnet; entsprechende PETG-Profile der Gruppe `Creality PETG`. Weitere gelistete eSUN- und Polymaker-PLA/PETG-Profile werden für den Vergleich auf die Generic-Materialgruppe abgebildet.

## Verbrauchsbuchung nach Druckende

[`creality_cfs_rfid_spoolman_usage.yaml`](creality_cfs_rfid_spoolman_usage.yaml)

Die Automation setzt die Verbuchungsmerker bei einem neuen Druckstart (`processing`) zurück. Bei `printing` → `completed` liest sie den aktiven Slot und ruft dessen RFID-Daten direkt vom CFS ab. Bei gültiger RFID-ID und positivem Verbrauch wird die Länge an die zugehörige Spoolman-Spule gemeldet. Die Creality-Länge in Zentimetern wird vor dem API-Aufruf in Millimeter umgerechnet.

Zum Schutz vor doppelten Abschlussmeldungen wird eine erneute Buchung unterdrückt, wenn **Dateiname und Zeitpunkt** mit der letzten erfolgreichen Buchung übereinstimmen und weniger als 180 Sekunden vergangen sind. Ist der Dateiname anders oder sind mindestens 180 Sekunden vergangen, wird die Buchung zugelassen. Die Merker werden erst nach einer erfolgreichen Spoolman-Antwort aktualisiert.

Der Filamentprofil- und Farbvergleich wird hier bewusst nicht wiederholt: Er findet bereits beim erkannten Filamentwechsel in der separaten Abgleich-Automation statt.

Die Erfolgsprotokollierung ist auf eine kurze Zeile reduziert. Der gemeldete Wert ist die verbrauchte Länge in Millimetern; eine Gramm-Angabe wird derzeit nicht ausgegeben, da diese Automation keinen bestätigten Gramm-Messwert verwendet.

## Protokollierung und Fehlersuche

Beide Automationen protokollieren unter dem Logger `creality.spoolman`. Für die Ablaufanalyse in Home Assistant den jeweiligen Trace der Automation öffnen. Bei einem fehlgeschlagenen RFID-Abruf ist zusätzlich der Fehler des Dienstes `creality_cfs.refresh_rfid` relevant.
