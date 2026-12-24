# Spoolman-Waage

**Spoolman-Waage** ist eine ESPHome-basierte Waage zur Erkennung und Gewichtserfassung von Filament-Spulen. Ein PN532 liest den RFID-Tag der Spule, die zugehörige Spule wird über die Spoolman-API gesucht und das gemessene Gewicht kann an Spoolman zurückgemeldet werden. Das Gerät ist bereits im produktiven Einsatz und läuft stabil.

## Funktionen

- Gewichtsmessung über einen HX711-Wägezellenverstärker.
- Auslesen von RFID-Tags über einen PN532 am I²C-Bus.
- Nachschlagen der Tag-UID in Spoolman.
- Anzeige von Gewicht, RFID-UID, Spuleninformationen und Statusmeldungen auf einem SSD1306-OLED.
- Konfigurierbare Spoolman-URL.
- Einstellbarer und gespeicherter Tara-Offset.
- Automatische Tara beim Kaltstart.
- Automatisches Ausschalten des Displays nach 60 Sekunden Inaktivität.
- Das Display bleibt eingeschaltet, solange mehr als 50 g auf der Waage liegen.

Bei jedem Neustart wird automatisch tariert.

Der aktuelle Aufbau verwendet ein monochromes SSD1306-OLED. Als nächste Erweiterung ist ein Touch-Farbdisplay vorgesehen; diese geplante Hardware-/UI-Erweiterung ist noch nicht Bestandteil der hier beschriebenen aktuellen Gerätekonfiguration.

## Home Assistant: Creality CFS RFID und Spoolman

Zum Projekt gehört eine Home-Assistant-Erweiterung für den Creality K2 Plus mit CFS. Sie besteht aus drei getrennt installierbaren Teilen:

1. **Custom Component `cfs_rfid`:** Liest die vollständigen RFID-Daten von CFS Box 1 bei Bedarf direkt aus `tn_data.json` im Drucker. Sie stellt vier RFID-Textsensoren und den Dienst `creality_cfs.refresh_rfid` bereit.
2. **Package `cfs_rfid.yaml`:** Definiert die REST-Befehle für Spoolman und SpoolmanSync sowie die Helfer zur Erkennung bereits verarbeiteter Drucksessions.
3. **Automationen:** Ordnen RFID-Spulen nach einem tatsächlichen Filamentwechsel automatisch dem CFS-Slot in SpoolmanSync zu und melden nach Druckende den Filamentverbrauch an Spoolman.

Die Erweiterung verwendet die vorhandenen Filament-, Farb-, Active-Slot- und Druckstatus-Entitäten des Druckers. Die CFS-RFID-Integration ist eigenständig und verändert `ha_creality_ws` nicht.

Die vollständige Installationsanleitung steht in [Home Assistant: CFS RFID und Spoolman](homeassistant/README.md).

## Hardware

Referenzaufbau auf einem ESP32-DevKit-kompatiblen ESP32-Board:

| Komponente / Signal | ESP32-Pin |
|---|---:|
| I²C SDA (OLED und PN532) | GPIO19 |
| I²C SCL (OLED und PN532) | GPIO18 |
| HX711 DOUT | GPIO17 |
| HX711 CLK | GPIO16 |
| Touch-Taste | GPIO4 |
| OLED | SSD1306, 128 × 64, I²C-Adresse 0x3C |

Zusätzlich werden eine Wägezelle mit HX711, ein PN532-RFID-Lesemodul und ein SSD1306-OLED benötigt. Die Module werden entsprechend ihrer Versorgungsspezifikation angeschlossen; die aktuelle Referenzkonfiguration verwendet den 3,3-V-Aufbau.

Die technische Beschreibung der lokal angepassten PN532-CFS-Komponente einschließlich ihrer Lese- und Schreibfunktionen steht in der [Komponentendokumentation](../my_components/pn532_cfs/README.md). Die Komponente ist Teil dieses Projekts und kein eigenständiger Writer.

## Spoolman konfigurieren

Die Entität **Spoolman URL** enthält die Basisadresse der Spoolman-Instanz. Der voreingestellte Wert lautet:

```text
http://jarvis:8000
```

Diesen Wert nach der Installation an die eigene Umgebung anpassen. Das Gerät verwendet die Spoolman-API, um anhand der gelesenen RFID-UID die passende Spule zu suchen. Die UID muss daher in Spoolman als Tag der betreffenden Spule hinterlegt sein.

Beim erfolgreichen Erkennen werden Spuleninformationen auf dem Display angezeigt. Eine nicht zugeordnete UID wird ebenfalls angezeigt, sodass sie anschließend in Spoolman zugewiesen werden kann.

## Bedienung und Display-Abschaltung

Die Gewichtsmessung wird automatisch gestartet, wenn ein RFID-Tag erkannt und Gewicht aufgelegt wird. Die Touch-Taste weckt das Display und setzt den 60-sekündigen Inaktivitätszeitraum zurück. Ein langer Tastendruck schreibt die Spoolman-Seriennummer nur dann auf den CFS-Tag, wenn die vorherigen Prüfungen erfolgreich waren und die Seriennummer auf der Fehler-/Ergebnisseite korrigiert werden kann. Nach Ablauf des Inaktivitätszeitraums prüft das Gerät, ob die Waage entlastet ist. Solange mehr als 50 g gemessen werden, bleibt das Display eingeschaltet und die Prüfung wird alle zehn Sekunden wiederholt. Ist die Waage entlastet, wird nur das Display ausgeschaltet; der ESP32 und die angeschlossenen Komponenten bleiben in Betrieb.

Ein erkannter oder entfernter RFID-Tag sowie eine Tastenbetätigung schalten das Display wieder ein. Ein Neustart und ein Factory Reset sind als ESPHome-Bedienelemente vorhanden.

## Kalibrierung

Die HX711-Messwerte werden in `spoolman_scale/hardware.yaml` über eine lineare Kalibrierung in Gramm umgerechnet. Die dort hinterlegten Kalibrierpunkte gehören zum aktuellen Aufbau und müssen bei einer anderen Wägezelle, Mechanik oder Montage überprüft und gegebenenfalls angepasst werden.

Der Tara-Offset wird als ESPHome-Number-Entität gespeichert. Beim Neustart wird automatisch tariert.

## Projektstruktur

- `hardware.yaml` – I²C, HX711, Sensoren, Text-/Number-Entitäten, Touch-Eingang und Restart-/Reset-Bedienelemente.
- `main.yaml` – Projektmetadaten, PN532-/Display-Konfiguration, Bootlogik und Display-Abschaltung.
- `scripts.yaml` – Spoolman-Abfragen, Statusverwaltung, Messablauf und Display-Abschaltung.
- `homeassistant/` – Custom Component, Package, Automationen und deren Installationsdokumentation.

Die Gerätekonfiguration liegt unter `devices/spoolman_scale.yaml`. Sie definiert Board, Pins und die eingebundenen Packages.

## Konfiguration prüfen und kompilieren

Vom Repository-Root aus:

```sh
esphome config devices/spoolman_scale.yaml
esphome compile devices/spoolman_scale.yaml
```

Zum Flashen und Starten kann statt `compile` der Befehl `run` verwendet werden.

Die lokale `devices/secrets.yaml` muss die WLAN- und API-Zugangsdaten enthalten. Zugangsdaten nicht in die versionierten Dateien eintragen.
