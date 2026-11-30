# Home-Assistant-Integration: Creality CFS RFID

Diese Integration gehört zum Projekt **Spoolman-Waage**. Sie liest die vollständigen RFID-Daten direkt aus der Datei `tn_data.json` des Creality-Druckers. Die vorhandene Integration `ha_creality_ws` wird nicht verändert.

## Bereitgestellte Sensoren

Es werden 16 Textsensoren angelegt:

- `sensor.k2plus_e3ba_cfs_box_1_slot_1_rfid` bis `sensor.k2plus_e3ba_cfs_box_1_slot_4_rfid`
- `sensor.k2plus_e3ba_cfs_box_2_slot_1_rfid` bis `sensor.k2plus_e3ba_cfs_box_2_slot_4_rfid`
- `sensor.k2plus_e3ba_cfs_box_3_slot_1_rfid` bis `sensor.k2plus_e3ba_cfs_box_3_slot_4_rfid`
- `sensor.k2plus_e3ba_cfs_box_4_slot_1_rfid` bis `sensor.k2plus_e3ba_cfs_box_4_slot_4_rfid`

Die Entity-IDs folgen demselben Home-Assistant-Schema wie die CFS-Sensoren von `ha_creality_ws`: Gerätename `k2plus_e3ba` plus Entitätsname `CFS Box N Slot N RFID`.

Jeder Sensor enthält den vollständigen, unveränderten String aus `base_data.Tn.vender[index]`. Der Wert `-1` wird ebenfalls unverändert ausgegeben. Die Felder werden nicht dekodiert oder umgeschrieben.

## Installation

1. Den Ordner `custom_components/cfs_rfid` aus diesem Verzeichnis nach `/config/custom_components/cfs_rfid` in Home Assistant kopieren.
2. Home Assistant neu starten.
3. Unter **Einstellungen → Geräte & Dienste → Integration hinzufügen** nach **Creality CFS RFID** suchen.
4. Die IP-Adresse des Druckers eingeben.

Die Integration liest ausschließlich:

```text
/mnt/UDISK/creality/userdata/box/tn_data.json
```

Der Zugriff erfolgt als Benutzer `root`. Das verwendete Firmware-Passwort wird nicht in der Konfiguration gespeichert.

## Aktualisierung und Fehlerverhalten

Die Datei wird alle fünf Sekunden neu gelesen. Bei einem SSH-, Authentifizierungs- oder JSON-Fehler schlägt die Aktualisierung fehl. Home Assistant markiert die Sensoren dann als nicht verfügbar; die zuletzt erfolgreich gelesenen Werte werden nicht durch leere oder erfundene Werte ersetzt.

## Hinweise

- T1 bis T4 sind die vier möglichen CFS-Boxen; A bis D sind deren vier Slots.
- Die Schreibweise `vender` entspricht dem tatsächlichen JSON-Schlüssel der Firmware.
- Die Integration benötigt eine Netzwerkverbindung vom Home-Assistant-System zum Drucker sowie ausgehende SSH-Verbindungen (TCP-Port 22).
- Die Integration benötigt `asyncssh`; Home Assistant installiert diese Python-Abhängigkeit anhand der Manifest-Datei.
