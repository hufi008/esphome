# ESPHome-Projekte

Dieses Repository bündelt mehrere ESPHome-Projekte, konkrete Gerätekonfigurationen sowie projektübergreifende und projektspezifische Hardware- und Softwarebausteine.

## Projekte und Dokumentation

| Projekt | Beschreibung | Dokumentation |
|---|---|---|
| **Saurons Auge** | Animiertes Auge mit Feuer-/Glutsimulation und Uhransichten auf einem runden GC9A01-Display. | [Projekt-README](saurons_eye/README.md) |
| **Spoolman-Waage** | RFID-gestützte Spulenwaage mit HX711, PN532, OLED und Spoolman-Anbindung. | [Projekt-README](spoolman_scale/README.md) · [Home-Assistant-Erweiterung](spoolman_scale/homeassistant/README.md) |
| **Voice Satellite** | ESP32-S3-basierter Home-Assistant-Sprachassistent mit Mikrofon, Audioausgabe, OLED und LED-Statusanzeige. | [Projekt-README](voice_satellite/README.md) |
| **EMO Nabu** | EMO-inspirierte Augenanimation auf dem vorhandenen Voice-Satellite-OLED; zunächst als Display-Prototyp. | [Projekt-README](emo_nabu/README.md) |
| **MusicBox** | Sendspin-Musikplayer mit Touchdisplay, I²S-Audio, Drehgeber und Bibliothek. | [Projekt-README](musicbox/README.md) |
| **Akkubox** | Batteriebetriebenes Sendspin-Gerät mit reduziertem Funktionsumfang. | [Projekt-README](akkubox/README.md) |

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
| `saurons_eye/`, `spoolman_scale/`, `voice_satellite/`, `emo_nabu/` | Projektpakete und jeweilige Projekt-READMEs |
| `my_components/` | Eigene ESPHome-Komponenten; Projektzuordnung und technische Dokumentation stehen in der [Komponentenübersicht](my_components/README.md) |
| `sounds/` | Audiodateien des Voice Satellite |
| `tests/` | Test- und Experimentierkonfigurationen |

## Konfigurationsprinzip

Die YAML-Dateien unter `devices/` beschreiben konkrete Geräte. Sie legen insbesondere ESP32-Board, Geräteidentität, GPIO-Belegung, Substitutionswerte und eingebundene Packages fest.

Die Projektverzeichnisse enthalten die jeweilige Funktionalität und projektspezifische Hardwaredefinitionen. `common/` bleibt auf wiederverwendbare, projektübergreifende Grundlagen beschränkt. Eigene ESPHome-Komponenten – sowohl projektübergreifende als auch projektspezifische – liegen in `my_components/`; ihre Zuordnung ist dort dokumentiert.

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

Alle Gerätekonfigurationen direkt unter `devices/` – ausgenommen Dateinamen, die `_IB` enthalten – lassen sich gesammelt prüfen bzw. kompilieren:

```powershell
.\scripts\config_all.ps1
.\scripts\compile_all.ps1
```

Beide Skripte arbeiten die Dateien einzeln und alphabetisch ab, setzen nach einem Fehler mit dem nächsten Gerät fort und geben am Ende eine Fehlerübersicht sowie einen Fehler-Exitcode aus. Die ESPHome-CLI muss im PATH verfügbar sein.

Gerätespezifische Befehle, Voraussetzungen und Besonderheiten stehen in der jeweiligen Projekt-README.

## Versionen

ESPHome-Mindestversionen und Projektversionen werden in den jeweiligen Projektpaketen gepflegt. Git-Tags und GitHub-Releases kennzeichnen veröffentlichte Projektstände. Vor einem ESPHome-Upgrade sind die betroffenen Konfigurationen zu validieren und zu kompilieren.
