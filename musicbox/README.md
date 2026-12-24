# MusicBox

Die MusicBox ist ein ESPHome-basierter Netzwerk-Musikplayer mit Sendspin, I²S-Audioausgabe, Touchdisplay, Drehgeber und Status-LED. Die Geräte verwenden ESP32-S3-Hardware. Die Wiedergabe wird über den nativen ESPHome-Sendspin-Stack und Music Assistant eingebunden.

## Gerätevarianten

Die konkreten Konfigurationen liegen unter `devices/`:

| Konfiguration | Display / Touch | Besonderheiten |
|---|---|---|
| `musicbox_1.yaml` | ILI9341, XPT2046 | Ältere Touch-Hardware und abweichende Pinbelegung; `page_off_min_press_ms: 0`. |
| `musicbox_3.yaml` | ILI9341, FT6336U | Kapazitiver Touch; dokumentierte Display-/Touch-Transformation wegen der Einbaulage. |
| `musicbox_4.yaml` | ST7796, FT6336U | Größeres Display; zusätzlich HTU21D-Klima-Sensor. |

Die Geräte teilen die MusicBox-Projektpakete, aber nicht jede Hardwaredefinition. Gerätespezifische Kommentare und Overrides sind beabsichtigt und dürfen nicht pauschal vereinheitlicht werden. Die IB-Konfigurationen befinden sich ebenfalls unter `devices/musicbox_IB*.yaml`; ihre konkrete Ausstattung ist dort festgelegt.

## Funktionen

- Sendspin-Client und Music-Assistant-Gruppenwiedergabe.
- I²S-Lautsprecherausgabe über MAX98357-kompatible Verstärker.
- LVGL-Touchoberfläche mit Mediensteuerung, Bibliothek, Helligkeit und Sleeptimer.
- Bedienung über KY-040-Drehgeber und Touchdisplay.
- Anzeige von Titel-/Albuminformationen, Albumcover, Uhrzeit, Wetter, Sonnenzeiten und Mondphase.
- WLAN-Status, Status-LED und Geräteinformationen.
- Restart- und Factory-Reset-Bedienelemente.

Der genaue Funktionsumfang und die verfügbaren UI-Elemente ergeben sich aus dem aktuellen Code. Zustände sollen aus den tatsächlichen ESPHome-/Sendspin-Ereignissen abgeleitet werden; keine künstlichen Sendspin-Zustände ergänzen.

## Architektur

| Datei | Zuständigkeit |
|---|---|
| `hardware.yaml` | SNTP-Zeit, Sonne/Mond, Home-Assistant-Wetterdaten, Sensoren, Drehgeber, I²S, Lautsprecher, Sendspin und grundlegende Hardware-Entitäten. |
| `display.yaml` | LVGL-Seiten, Widgets, Darstellung, Touchverhalten und visuelle Statusanzeige. |
| `library.yaml` | Medienbibliothek und Navigationslogik. |
| `main.yaml` | Projektmetadaten, Bootablauf, Gesten, Skripte, Timer und Automationen. |

Gerätekonfigurationen in `devices/` binden die passenden gemeinsamen und projektspezifischen Packages ein. Displaytreiber und Touchcontroller liegen als wiederverwendbare Bausteine in `common/`. Lokale Komponenten wie `gesture_rotary`, `my_moon` und `sendspin_palette` liegen in `my_components/`.

## Voraussetzungen

- ESPHome **2026.12.0 oder neuer** (Projekt-Mindestversion ist in `main.yaml` festgelegt).
- ESP32-S3-Gerät mit passender Display-, Touch- und Audioverdrahtung.
- WLAN und ESPHome API.
- Music Assistant mit Sendspin-Unterstützung.
- Lokale Secrets, insbesondere WLAN/API/OTA sowie Standortkoordinaten für Sonnen- und Monddaten.
- Eine passende Home-Assistant-Wetterentität; Standardwert ist in den Gerätesubstitutionen angegeben.

Secrets gehören ausschließlich in lokale, nicht versionierte Dateien.

## Konfiguration prüfen und kompilieren

Vom Repository-Root aus, jeweils mit der gewünschten Gerätekonfiguration:

```powershell
esphome config .\devices\musicbox_1.yaml
esphome compile .\devices\musicbox_1.yaml

esphome config .\devices\musicbox_3.yaml
esphome compile .\devices\musicbox_3.yaml

esphome config .\devices\musicbox_4.yaml
esphome compile .\devices\musicbox_4.yaml
```

Die IB-Konfigurationen werden entsprechend mit ihrem jeweiligen Dateinamen geprüft und kompiliert. Lokale `build_path`-Einträge können gerätespezifisch sein und dürfen nicht ohne Rücksprache entfernt oder verändert werden.

## Hinweise zur Entwicklung

Die verbindlichen allgemeinen Regeln stehen in [Arbeitsweise mit AI](../docs/arbeitsweise-mit-ai.md). Hardwareunterschiede, Pinbelegungen und Kommentare in den einzelnen Gerätedateien haben Vorrang vor einer vermeintlichen Vereinheitlichung. Vor Änderungen an Sendspin- oder ESPHome-Schnittstellen die passende ESPHome-Version und den tatsächlichen Quellcode prüfen.
