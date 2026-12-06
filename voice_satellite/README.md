# Voice Satellite

**Voice Satellite V1.0** ist ein ESPHome-basierter Sprachassistent für Home Assistant auf einem ESP32-S3 DevKitC-1. Das Gerät kombiniert ein Stereo-Mikrofon, einen Stereo-Lautsprecherausgang, ein OLED-Display, einen WS2812-LED-Strip und vier Tasten.

## Funktionen

### Sprachassistent

- Home-Assistant Voice Assistant mit lokalem Wake Word **„Okay Nabu“** über Micro Wake Word.
- Zwei Mikrofonkanäle des INMP441 werden dem Voice Assistant als getrennte Kanäle bereitgestellt.
- Audioverarbeitung mit automatischer Verstärkung, Rauschunterdrückung und konfigurierbarem Lautstärkemultiplikator.
- Akustische Rückmeldungen für Boot, Tastendrücke, Wake Word, Verbindungsereignisse, Fehler und Timeralarme.
- Mikrofon-Stummschaltung über eine Taste; bei stummgeschaltetem Mikrofon wird Micro Wake Word angehalten.

### Audio

- I²S-Audioausgang über MAX98357A-Verstärker.
- Getrennte Pipelines für UI-Sounds, Voice-Assistant-Ansagen, Musik und Home-Assistant-Ansagen. Alle vier Pipelines werden über Resampler und einen Mixer auf den gemeinsamen Lautsprecherausgang geführt.
- Music Assistant steuert den ESPHome Music Player; Titel, Interpret und Album werden dynamisch über eine Home-Assistant-Automation übergeben.
- Lautstärkeregelung in 5-%-Schritten.
- Lautsprecher-Mute und Volume-Anzeige auf dem Display.

### Display und Status

- SSD1306-OLED mit 128 × 64 Pixeln.
- Statuszeile mit WLAN-Qualität, Home-Assistant-/Voice-Assistant-Verbindung, Mikrofon-Mute und Audiozustand.
- Info-Seiten für Uhrzeit, Datum, Wochentag, Temperatur/Luftfeuchtigkeit, Mondphase, Sonnenzeiten und Wetter.
- Anzeige aktiver Home-Assistant-Timer; bei Timerende erscheint ein Alarm-Overlay.
- Konfigurierbare Anzeigedauer der Info-Seiten und Fortschrittsanzeige.

### LED-Statusanzeige

Der WS2812-Strip zeigt den aktuellen Gerätezustand an. Es gibt getrennte Effekte für Boot, Idle, Wiedergabe/Pause, Assistant-Phasen sowie Lautstärke, Fehler und Timeralarm. Die LED-Ausgabe folgt derselben Prioritätslogik wie die Displayzustände.

## Tastenbelegung

Die vier Tasten unterscheiden zwischen kurzem und langem Druck.

| Taste | Kurzer Druck (bis 0,5 s) | Langer Druck (ab 1 s) |
|---|---|---|
| 1 | Voice Assistant starten oder laufenden Vorgang stoppen | Music Player ein-/ausschalten |
| 2 | Music Player Play/Pause | Music Player Stop |
| 3 | Lautstärke verringern | Lautsprecher stummschalten bzw. Stummschaltung aufheben |
| 4 | Lautstärke erhöhen | Mikrofon stummschalten bzw. Stummschaltung aufheben |

Taste 2 steuert den Music-Assistant-Player über HA-Scripts. Die Scripts und die Metadaten-Automation liegen gemeinsam im Home-Assistant-Package `voice_satellite/home_assistant_music_metadata.yaml`. Der Power-Schalter ist lokal im ESPHome-Gerät; beim Ausschalten wird zusätzlich der MA-Player gestoppt.

## Hardware

Referenzaufbau:

- ESP32-S3 DevKitC-1
- Zwei INMP441-Mikrofone als Stereo-Eingang
- Zwei MAX98357A-Verstärker am gemeinsamen Stereo-I²S-Ausgang
- SSD1306-OLED, 128 × 64 Pixel, I²C-Adresse 0x3C
- WS2812-LED-Strip mit 10 LEDs
- Vier TTP221-Touch-Tasten
- HTU21D Temperatur-/Luftfeuchtigkeitssensor

### Pinbelegung

| Funktion | GPIO |
|---|---:|
| I²C SDA | GPIO17 |
| I²C SCL | GPIO18 |
| HTU21D | I²C, Adresse 0x40 |
| WS2812 DIN | GPIO8 |
| INMP441 WS | GPIO6 |
| INMP441 SCK | GPIO5 |
| INMP441 SD | GPIO4 |
| MAX98357A LRC | GPIO40 |
| MAX98357A BCLK | GPIO39 |
| MAX98357A DIN | GPIO38 |
| Taste 1 | GPIO11 |
| Taste 2 | GPIO12 |
| Taste 3 | GPIO13 |
| Taste 4 | GPIO14 |

Die genaue Verdrahtung der Verstärker, Mikrofone und Tasten muss zum verwendeten Modul passen. Die Pinbelegung ist in `devices/voice_satellite_1.yaml` zentral über Substitutionswerte definiert.

## Home Assistant und Konfiguration

Das Gerät benötigt eine funktionierende ESPHome-API-Verbindung zu Home Assistant sowie die dort konfigurierte Voice-Assistant-Integration.

Für Music Assistant muss das Home-Assistant-Package aus `voice_satellite/home_assistant_music_metadata.yaml` eingebunden werden. Es enthält die Metadaten-Automation sowie die Scripts für Play/Pause und Stop. Die MA-Player-Entity wird dynamisch über ihr `active_queue`-Attribut gesucht. Die wechselnde MA-Entity-ID (z. B. mit einem angehängten `_2`) wird nicht fest codiert. Als Zuordnung dient die Entity-ID des ESPHome-Players, auf den die MA-Queue zeigt. Die drei ESPHome-Textentitäten heißen standardmäßig `text.voice_satellite_1_music_album`, `text.voice_satellite_1_music_title` und `text.voice_satellite_1_music_artist`.

Die Wetterseite verwendet standardmäßig die Entität:

```yaml
weather_entity: "weather.forecast_home"
```

Diese Substitution kann in `devices/voice_satellite_1.yaml` an die eigene Wetter-Entität angepasst werden.

Der HTU21D wird über den gemeinsamen Hardware-Baustein eingebunden. Für die Info-Seiten werden außerdem Home-Assistant-Zeit und – für die Wetteranzeige – eine passende Wetter-Entität benötigt.

## Projektstruktur

Die Gerätekonfiguration `devices/voice_satellite_1.yaml` legt Board, Pins und Packages fest.

Im Verzeichnis `voice_satellite/` sind die Funktionen aufgeteilt:

- `hardware.yaml` – I²C, Sensor, Tasten, LEDs, I²S, Mikrofon, Lautsprecher, Audio-Dateien und Bildressourcen.
- `main.yaml` – Projektmetadaten, Bootablauf und Registrierung der Info-Seiten.
- `assistant.yaml` – Micro Wake Word, Voice Assistant, Ereignisse und Timer.
- `audio.yaml` – Audio-Rückmeldungen und Media-Player-Ereignisse.
- `buttons.yaml` – Kurz-/Langdruck-Funktionen der vier Tasten.
- `display.yaml` – Statussymbole, Display-Rendering, Info-Seiten-Taktung und Inhaltsaktualisierung.
- `modes.yaml` und `modes.h` – priorisierte Content-, Assistant- und Overlay-Modi.
- `ledstrip.yaml` – LED-Effekte und deren Prioritätssteuerung.
- `info_*.yaml` – einzelne Info-Seiten und Timeranzeige.
- `utils.h` – gemeinsame Hilfsfunktionen für die Displaydarstellung.

Gemeinsame Hardware- und Sensorbausteine liegen in `common/`; Audio-Dateien befinden sich in `sounds/`.

## Konfiguration prüfen und kompilieren

Vom Repository-Root aus:

```sh
esphome config devices/voice_satellite_1.yaml
esphome compile devices/voice_satellite_1.yaml
```

Zum Flashen und Starten kann statt `compile` der Befehl `run` verwendet werden.

Die lokale `devices/secrets.yaml` muss die WLAN- und API-Zugangsdaten enthalten. Secrets dürfen nicht eingecheckt werden.
