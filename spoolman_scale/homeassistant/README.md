# Home-Assistant-Integration: Creality CFS

Die Integration liest die vollständigen RFID-Daten des Creality CFS direkt aus der Datei `tn_data.json` des Druckers. Sie ist eine eigenständige CFS-Funktion und unabhängig von Spoolman, der Spoolman-Waage und `ha_creality_ws`. Die vorhandene Integration `ha_creality_ws` wird nicht verändert.

## Bereitgestellte Sensoren

Es werden ausschließlich vier Textsensoren für CFS Box 1 angelegt:

- `sensor.k2plus_e3ba_cfs_box_1_slot_1_rfid`
- `sensor.k2plus_e3ba_cfs_box_1_slot_2_rfid`
- `sensor.k2plus_e3ba_cfs_box_1_slot_3_rfid`
- `sensor.k2plus_e3ba_cfs_box_1_slot_4_rfid`

Die Entity-IDs folgen demselben Home-Assistant-Schema wie die CFS-Sensoren von `ha_creality_ws`: Gerätename `k2plus_e3ba` plus Entitätsname `CFS Box 1 Slot N RFID`.

Jeder Sensor enthält den vollständigen, unveränderten RFID-String aus `base_data.T1.vender[A-D]`. Der Wert `-1` wird ebenfalls unverändert ausgegeben. Die Felder werden nicht dekodiert oder umgeschrieben. Die Boxen T2 bis T4 werden vollständig ignoriert.

## Installation

1. Den Ordner `custom_components/cfs_rfid` aus diesem Verzeichnis nach `/config/custom_components/cfs_rfid` in Home Assistant kopieren.
2. Home Assistant neu starten.
3. Unter **Einstellungen → Geräte & Dienste → Integration hinzufügen** nach **Creality CFS** suchen.
4. Die IP-Adresse des Druckers eingeben.

Beim Einrichten wird nur die IP-Adresse gespeichert. Es wird dabei noch keine SSH-Verbindung zum Drucker aufgebaut und die Erreichbarkeit nicht getestet. Der erste SSH-Zugriff erfolgt erst beim ersten Aufruf des Aktualisierungsdienstes.

Die Integration liest ausschließlich:

```text
/mnt/UDISK/creality/userdata/box/tn_data.json
```

Der Zugriff erfolgt als Benutzer `root`. Das verwendete Firmware-Passwort wird nicht in der Konfiguration gespeichert.

## Aktualisierung ohne regelmäßiges Polling

Beim Laden der Integration und im normalen Betrieb wird keine SSH-Abfrage ausgeführt. Es gibt kein Aktualisierungsintervall.

Die vier Sensoren werden ausschließlich durch den Home-Assistant-Dienst `creality_cfs.refresh_rfid` aktualisiert. Der Dienst kehrt erst zurück, wenn der SSH-Abruf und die Aktualisierung abgeschlossen sind. Bei einem SSH-, Authentifizierungs- oder JSON-Fehler schlägt der Dienst fehl; die zuletzt erfolgreich gelesenen Sensorwerte bleiben erhalten.

Der Dienst unterstützt eine Antwort. Beim manuellen Aufruf unter **Entwicklerwerkzeuge → Aktionen** werden die frisch gelesenen RFID-Werte sowie der Aktualisierungszeitpunkt als Antwort angezeigt.

Beispiel für den Aufruf in einer Automation:

```yaml
actions:
  - action: creality_cfs.refresh_rfid
    response_variable: cfs_rfid_result
```

Die Antwort hat folgende Struktur:

```yaml
updated_at: "2026-12-01T17:00:00+01:00"
boxes:
  box_1:
    slot_1: "vollständiger RFID-String"
    slot_2: "vollständiger RFID-String"
    slot_3: "vollständiger RFID-String"
    slot_4: "vollständiger RFID-String"
```

Die Werte können in den folgenden Aktionen über `cfs_rfid_result.boxes.box_1.slot_1` usw. verwendet werden. Die Automation kann direkt nach dem Dienstaufruf fortfahren; eine zusätzliche Wartezeit ist nicht erforderlich.

## Technische Hinweise

- Es wird nur `base_data.T1` ausgewertet; `T2` bis `T4` werden nicht gelesen oder validiert.
- Die Schreibweise `vender` entspricht dem tatsächlichen JSON-Schlüssel der Firmware.
- Die Integration benötigt eine Netzwerkverbindung vom Home-Assistant-System zum Drucker sowie ausgehende SSH-Verbindungen (TCP-Port 22).
- Die Integration benötigt `asyncssh`; Home Assistant installiert diese Python-Abhängigkeit anhand der Manifest-Datei.
