# ESPHome-Projekte

Dieses Repository bündelt mehrere ESPHome-Projekte, konkrete Gerätekonfigurationen sowie gemeinsam verwendete Hardware- und Softwarebausteine.

## Projekte und Dokumentation

| Projekt | Beschreibung | Dokumentation |
|---|---|---|
| **Saurons Auge** | Animiertes Auge mit Feuer-/Glutsimulation und Uhransichten auf einem runden GC9A01-Display. | [Projekt-README](saurons_eye/README.md) |
| **Spoolman-Waage** | RFID-gestützte Spulenwaage mit HX711, PN532, OLED und Spoolman-Anbindung. | [Projekt-README](spoolman_scale/README.md) · [Home-Assistant-Erweiterung](spoolman_scale/homeassistant/README.md) |
| **Voice Satellite** | ESP32-S3-basierter Home-Assistant-Sprachassistent mit Mikrofon, Audioausgabe, OLED und LED-Statusanzeige. | [Projekt-README](voice_satellite/README.md) |
| **MusicBox** | Sendspin-Musikplayer mit Touchdisplay, I²S-Audio, Drehgeber und Bibliothek. | [Projekt-README](musicbox/README.md) |
| **Akkubox** | Batteriebetriebenes Sendspin-Gerät mit reduziertem Funktionsumfang. | [Projekt-README](akkubox/README.md) |
| **RFID CFS Writer** | ESPHome-Gerät zum Beschreiben von RFID-Tags für das Creality Filament System. | [Projekt-README](rfid_cfs/README.md) |
| **PN532 CFS-Komponente** | Lokale ESPHome-Komponente mit CFS-spezifischen PN532-Funktionen. | [Komponenten-README](my_components/pn532_cfs/README.md) |

## Zusammenarbeit und Entwicklung

- Verbindliche Regeln für AI-gestützte Arbeiten stehen in [Arbeitsweise mit AI](docs/arbeitsweise-mit-ai.md).
- Branches, Commits, Versionsnummern und Releases sind in der [Branch-Strategie](docs/branch-strategie.md) beschrieben.
- [Gerätekonfigurationen](devices/README.md) erklärt den Aufbau des Verzeichnisses `devices/`.

## Repository-Aufbau

| Verzeichnis | Inhalt |
|---|---|
| `devices/` | Konfigurationen konkreter Geräte: Board, Name, Pinbelegung, Substitutionen und Package-Auswahl |
| `common/` | Wiederverwendbare Board-Grundlagen, generische Hardware-Bausteine und Sensor-Konfigurationen |
| `musicbox/`, `akkubox/` | Projektpakete und Projekt-READMEs |
| `saurons_eye/`, `spoolman_scale/`, `voice_satellite/` | Projektpakete und jeweilige Projekt-READMEs |
| `rfid_cfs/` | Dokumentation des RFID-CFS-Writers |
| `my_components/` | Eigene ESPHome-Komponenten |
| `sounds/` | Audiodateien des Voice Satellite |
| `tests/` | Test- und Experimentierkonfigurationen |

## Konfigurationsprinzip

Die YAML-Dateien unter `devices/` beschreiben konkrete Geräte. Sie legen insbesondere ESP32-Board, Geräteidentität, GPIO-Belegung, Substitutionswerte und eingebundene Packages fest.

Die Projektverzeichnisse enthalten die jeweilige Funktionalität und projektspezifische Hardwaredefinitionen. `common/` bleibt auf wiederverwendbare, projektübergreifende Grundlagen beschränkt. Gemeinsame ESPHome-Komponenten liegen in `my_components/`.

## Voraussetzungen

- Eine lokal installierte ESPHome-CLI in einer zur jeweiligen Konfiguration passenden Version.
- WLAN-Zugangsdaten und gegebenenfalls API-/OTA-Schlüssel in lokalen Secrets.
- Die benötigten Home-Assistant-Entitäten und Integrationen für Funktionen, die auf Home Assistant zugreifen.

Secrets und andere Zugangsdaten gehören nicht ins Git-Repository.

## Konfiguration prüfen und kompilieren

Alle Befehle werden vom Repository-Root aus ausgeführt. Beispiel:

```powershell
esphome config .\devices\spoolman_scale.yaml
esphome compile .\devices\spoolman_scale.yaml
```

Gerätespezifische Befehle, Voraussetzungen und Besonderheiten stehen in der jeweiligen Projekt-README.

## Versionen

ESPHome-Mindestversionen und Projektversionen werden in den jeweiligen Projektpaketen gepflegt. Git-Tags und GitHub-Releases kennzeichnen veröffentlichte Projektstände. Vor einem ESPHome-Upgrade sind die betroffenen Konfigurationen zu validieren und zu kompilieren.
