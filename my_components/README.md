# Eigene ESPHome-Komponenten

Dieses Verzeichnis enthält lokal entwickelte ESPHome-Komponenten. Sie sind keine eigenständigen Projekte: Eine Komponente kann genau einem Projekt zugeordnet sein oder von mehreren Projekten verwendet werden.

Die Dokumentation ist deshalb auf drei Ebenen aufgeteilt:

- **Diese Datei** gibt einen Überblick über alle lokalen Komponenten, ihre Projektzuordnung und ihren Einsatzstatus.
- **Die README im Komponentenverzeichnis** beschreibt die technische Schnittstelle, Implementierung, Herkunft und Einschränkungen der Komponente.
- **Die Projekt-README** beschreibt, warum und wie das jeweilige Projekt die Komponente verwendet.

Eine lokale Komponente ist kein eigenständiges Projekt. Für Komponenten, die lediglich Teil eines Projekts sind, wird daher keine zusätzliche Projekt-README auf oberster Ebene angelegt. Wird eine Komponente projektübergreifend genutzt, werden alle Verwender hier aufgeführt; die konkrete Nutzung bleibt in den jeweiligen Projekt-READMEs dokumentiert.

## Komponenten nach Projekt

### Spoolman-Waage

| Komponente | Zweck | Technische Dokumentation |
|---|---|---|
| `pn532_cfs` | PN532-Anbindung mit Creality-CFS-RFID-Unterstützung; liest Tagdaten und kann die sechsstellige Seriennummer gezielt ändern. | [pn532_cfs/README.md](pn532_cfs/README.md) |

Die Komponente ist Bestandteil der produktiv eingesetzten Spoolman-Waage. Sie ist kein separates CFS-Writer-Projekt.

### MusicBox

| Komponente | Zweck | Technische Dokumentation |
|---|---|---|
| `gesture_rotary` | Verknüpft Drehgeber und Taster mit LVGL-Gesten und Callback-Aktionen. | Noch nicht separat dokumentiert |
| `my_moon` | Stellt die Mondphase als ESPHome-Textsensor bereit. | Noch nicht separat dokumentiert |
| `sendspin_palette` | Stellt die von Sendspin gelieferten Farbrollen und Farbänderungs-Callbacks bereit. | Noch nicht separat dokumentiert |
| `speaker_source` | Stellt die Audioausgabe über eine Speaker-Media-Pipeline bereit. | Noch nicht separat dokumentiert |

Die Zuordnung beschreibt die Verwendung in der MusicBox-Konfiguration. Die eigentliche Bedien- und Projektlogik ist in [musicbox/README.md](../musicbox/README.md) dokumentiert.

## Weitere Komponenten

Weitere Verzeichnisse enthalten unter anderem Sendspin-, Media-Player-, Media-Source-, Speaker- und Sensor-Komponenten. Ihre Zuordnung zu Projekten und ihr jeweiliger Einsatzstatus müssen anhand der aktiven Gerätekonfigurationen beurteilt werden; der bloße Bestand im Verzeichnis bedeutet nicht, dass eine Komponente aktuell produktiv verwendet wird.

Insbesondere werden hier keine separaten Projekte aus einzelnen Komponentenverzeichnissen abgeleitet. Nicht mehr verwendete oder nur experimentelle Komponenten sollten als solche gekennzeichnet oder nach Prüfung entfernt werden.

## Pflege der Dokumentation

Wenn eine Komponente neu hinzukommt oder in einem weiteren Projekt eingesetzt wird:

1. Projektzuordnung und Einsatzzweck in dieser Übersicht ergänzen.
2. Technische Details in der Komponenten-README dokumentieren, sofern sie über eine reine Kurzbeschreibung hinausgehen.
3. Die konkrete Einbindung und Funktion im jeweiligen Projekt-README beschreiben.

Änderungen an einer Komponente sollten außerdem darauf geprüft werden, welche anderen Projekte sie verwenden. Eine projektspezifische Anpassung darf andere Nutzer der Komponente nicht unbeabsichtigt verändern.
