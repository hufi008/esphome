# ESPHome-Projekte

Dieses Repository bündelt mehrere ESPHome-Projekte, die zugehörigen Gerätekonfigurationen sowie gemeinsam verwendete Hardware- und Board-Bausteine.

## Projekte

| Projekt | Beschreibung | Dokumentation |
|---|---|---|
| **Saurons Auge** | Animiertes Auge mit Feuer-/Glutsimulation und zwei Uhransichten auf einem runden GC9A01-Display. | [saurons_eye/README.md](saurons_eye/README.md) |
| **Spoolman-Waage** | RFID-gestützte Spulenwaage mit HX711, PN532, OLED und Spoolman-Anbindung. Enthält zusätzlich die Home-Assistant-Erweiterung für Creality CFS und Spoolman. | [spoolman_scale/README.md](spoolman_scale/README.md) · [Home-Assistant-Anleitung](spoolman_scale/homeassistant/README.md) |
| **Voice Satellite** | ESP32-S3-basierter Home-Assistant-Sprachassistent mit Mikrofon, Lautsprechern, OLED und LED-Statusanzeige. | [voice_satellite/README.md](voice_satellite/README.md) |
| **MusicBox / AntBox** | Musikplayer- und Sendspin-Konfigurationen mit Display, Audio und LEDs. | Projektdateien in `musicbox/` und Gerätekonfigurationen in `devices/` |
| **Akkubox** | Akkubetriebenes Sendspin-Gerät mit reduziertem Funktionsumfang. | Projektdateien in `akkubox/` und Gerätekonfigurationen in `devices/` |
| **RFID CFS Writer** | Gerätekonfiguration zum Beschreiben von RFID-Tags für das Creality Filament System. | `devices/rfid_cfs.yaml` |

## Repository-Aufbau

| Verzeichnis | Inhalt |
|---|---|
| `devices/` | Konfigurationen der konkreten Geräte: Board, Name, Pinbelegung, Substitutionswerte und eingebundene Packages |
| `common/` | Wiederverwendbare Board-Grundlagen, generische Hardware-Bausteine und Sensor-Konfigurationen |
| `saurons_eye/` | Hardware- und Funktionspakete für Saurons Auge |
| `spoolman_scale/` | Hardware- und Funktionspakete für die Spoolman-Waage sowie die Home-Assistant-Erweiterung |
| `voice_satellite/` | Hardware-, Assistant-, Audio-, Display-, Tasten-, LED- und Info-Seiten-Pakete für den Voice Satellite |
| `musicbox/`, `akkubox/` | Projektpakete für MusicBox/AntBox und Akkubox |
| `my_components/` | Eigene ESPHome-Komponenten |
| `sounds/` | Audiodateien des Voice Satellite |
| `tests/` | Test- und Experimentierkonfigurationen |

## Konfigurationsprinzip

Die YAML-Dateien unter `devices/` beschreiben ein konkretes Gerät. Sie legen insbesondere fest:

- ESP32-Board und gerätespezifische Substitutionswerte,
- GPIO-Belegung und angeschlossene Hardware,
- welche Projekt- und Hardware-Packages eingebunden werden.

Die Projektverzeichnisse enthalten die jeweilige Funktionalität und die dazugehörigen Hardware-Definitionen. `common/` bleibt auf wiederverwendbare, projektübergreifende Grundlagen beschränkt; projektspezifische Abläufe gehören in das jeweilige Projektverzeichnis.

Gemeinsame ESPHome-Komponenten liegen in `my_components/`.

## Voraussetzungen

- Eine lokal installierte ESPHome-CLI in einer zur jeweiligen Konfiguration passenden Version.
- WLAN-Zugangsdaten und gegebenenfalls API-/OTA-Schlüssel in einer lokalen `secrets.yaml`.
- Die benötigten Home-Assistant-Entitäten und Integrationen für Funktionen, die auf Home Assistant zugreifen.

Secrets und andere Zugangsdaten gehören nicht ins Git-Repository. Die lokalen Secret-Dateien werden von Git ignoriert.

## Konfiguration prüfen und kompilieren

Alle Befehle werden vom Repository-Root aus ausgeführt. Beispiel für eine Konfiguration ohne Leerzeichen im Dateinamen:

```sh
esphome config devices/spoolman_scale.yaml
esphome compile devices/spoolman_scale.yaml
```

Beispiel für Saurons Auge:

```sh
esphome config "devices/Saurons Eye s3.yaml"
esphome compile "devices/Saurons Eye s3.yaml"
```

Die konkreten Befehle und gerätespezifischen Hinweise stehen zusätzlich in der jeweiligen Projekt-README.

## Versionshinweise

Die ESPHome-Projektmetadaten (`esphome.project`) werden in den jeweiligen Projektpaketen gepflegt. Git-Tags und GitHub-Releases kennzeichnen veröffentlichte Projektstände. Bei einem ESPHome-Upgrade sollten die betroffenen Gerätekonfigurationen zunächst mit der neuen Version validiert und anschließend kompiliert werden.
