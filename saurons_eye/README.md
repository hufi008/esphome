# Saurons Eye

**Saurons Eye V1.0** ist ein ESPHome-Projekt für ein animiertes Auge von Sauron. Auf demselben runden Display stehen zusätzlich eine analoge und eine digitale Uhr mit Datum zur Verfügung.

Das Projekt verwendet ein GC9A01A-Farbdisplay mit 240 × 240 Pixeln und unterstützt zwei ESP32-Varianten:

- ESP32-C3 SuperMini
- ESP32-S3 SuperMini

Beide Varianten verwenden dieselbe Animations- und Displaylogik. Pinbelegung und Animationsparameter werden in der jeweiligen Gerätekonfiguration festgelegt.

## Funktionen

- Animiertes Auge mit prozeduraler Feuer-/Glutsimulation.
- Sanftes Auslaufen der Glut, wenn der Augenmodus verlassen oder das Display ausgeschaltet wird.
- Analoge Uhr mit Datum.
- Digitale Uhr mit Datum und Sekundenanzeige.
- Umschaltbare Anzeige über die Home-Assistant-Entität **Anzeigemodus**.
- Display ein-/ausschalten über **Anzeige**.
- Optionale FPS-Anzeige zur Beobachtung der Bildrate.
- Neustart-Schaltfläche.

Die Uhransichten verwenden die von Home Assistant bereitgestellte Zeit. Solange noch keine gültige Uhrzeit verfügbar ist, erscheint ein Wartehinweis.

## Hardware

- ESP32-C3 SuperMini oder ESP32-S3 SuperMini
- Rundes GC9A01A-TFT-Display, 240 × 240 Pixel
- SPI-Anbindung

### Pinbelegung

| Signal | ESP32-C3 SuperMini | ESP32-S3 SuperMini |
|---|---:|---:|
| Display RESET | GPIO0 | GPIO9 |
| Display CS | GPIO1 | GPIO10 |
| Display DC | GPIO2 | GPIO11 |
| SPI MOSI | GPIO3 | GPIO12 |
| SPI CLK | GPIO4 | GPIO13 |

Die Displayinitialisierung und der SPI-Bus werden über `common/GC9A01.yaml` bereitgestellt.

## Home-Assistant-Entitäten

| Entität | Funktion |
|---|---|
| **Anzeige** | Schaltet das Display ein oder aus. |
| **Anzeigemodus** | Wählt „Saurons Auge“, „Uhrzeit/Datum (analog)“ oder „Uhrzeit/Datum (digital)“. |
| **FPS anzeigen** | Blendet die gemessene Bildrate ein. |
| **Restart** | Startet das Gerät neu. |

Die Uhrzeit kommt über die Home-Assistant-Time-Plattform. Eine funktionierende Home-Assistant-Verbindung und eine gültige Zeit sind für die Uhransichten erforderlich.

## Projektstruktur

- `hardware.yaml` – Home-Assistant-Entitäten, Zeitquelle und Fonts.
- `main.yaml` – Display-Rendering, Augenanimation, Feuer-/Glutsimulation und Uhransichten.

Die Gerätekonfigurationen liegen unter `devices/`:

- `Saurons Eye c3.yaml`
- `Saurons Eye s3.yaml`

Dort stehen Geräteidentität, Pinbelegung und die jeweiligen Animationsparameter. Die Board-Grundlagen befinden sich in `common/base-c3_supermini.yaml` beziehungsweise `common/base-s3_supermini.yaml`.

## Konfiguration prüfen und kompilieren

Vom Repository-Root aus:

```sh
esphome config "devices/Saurons Eye c3.yaml"
esphome compile "devices/Saurons Eye c3.yaml"

esphome config "devices/Saurons Eye s3.yaml"
esphome compile "devices/Saurons Eye s3.yaml"
```

Zum Flashen und Starten kann statt `compile` der Befehl `run` verwendet werden.

Die lokalen ESPHome-Secrets müssen vorhanden sein. Zugangsdaten dürfen nicht in die versionierten YAML-Dateien eingetragen werden.
