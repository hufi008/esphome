# RFID CFS Writer

Dieses ESPHome-Gerät dient zum Beschreiben von RFID-Tags für das Creality Filament System (CFS). Die konkrete Gerätekonfiguration liegt unter `devices/rfid_cfs.yaml`.

## Aktueller Aufbau

- ESP32-DevKit-kompatibles Board (`esp32dev`) mit Arduino-Framework.
- PN532/CFS-RFID-Funktionalität über eine lokale ESPHome-Komponente aus `my_components/`.
- I²C auf GPIO21 (SDA) und GPIO22 (SCL).
- Lokaler ESPHome-API-Dienst `write_filament_tag`, der einen String-Payload entgegennimmt und an die Komponente zum Schreiben übergibt.
- Aktualisierung der Komponente im 2-Sekunden-Intervall.

## Konfiguration und Verwendung

Die Gerätekonfiguration bindet die lokale Komponente ein und stellt den API-Dienst bereit. API-Verschlüsselung, OTA-Passwort und WLAN-Zugangsdaten kommen aus lokalen Secrets.

Vom Repository-Root aus:

```powershell
esphome config .\devices\rfid_cfs.yaml
esphome compile .\devices\rfid_cfs.yaml
```

Der Dienst ist nur für ein vertrauenswürdiges, entsprechend berechtigtes Home-Assistant-/ESPHome-Umfeld vorgesehen. Keine RFID-Payloads oder Secrets in öffentliche Logs oder Repository-Dateien übernehmen.

## Abgrenzung zur Spoolman-Waage

Der RFID CFS Writer ist eine separate Gerätekonfiguration. Die PN532-CFS-Komponente und die RFID-Lesefunktionen der [Spoolman-Waage](../spoolman_scale/README.md) sind nicht automatisch gleichbedeutend mit der Writer-Funktion. Maßgeblich sind die tatsächlich implementierten Funktionen in `my_components/`.

## Komponentenhinweise

Die lokale Komponente liegt in `my_components/`. Ihre README und `UPSTREAM.md` dokumentieren den Quellstand und die Abweichungen von ESPHome-Upstream. Diese Komponentendokumentation ist maßgeblich für Details des RFID-Protokolls.
