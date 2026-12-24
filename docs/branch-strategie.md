# Branch- und Release-Strategie

Diese Regeln beschreiben die tatsächliche Entwicklungsweise im Repository `hufi008/esphome`.

## Grundprinzip

- `main` ist der stabile, integrierte Gesamtstand der aktiv gepflegten Projekte.
- Feature-Branches isolieren neue Funktionen, größere Umbauten, Experimente und thematisch zusammenhängende Änderungen.
- Kleine, klar begrenzte und risikoarme Korrekturen können direkt auf `main` erfolgen.
- Releases markieren bewusst abgeschlossene und ausreichend geprüfte Projektstände.
- `master` ist kein Bestandteil des aktuellen regulären Workflows. Es gibt keine geplante MusicBox-Portierung von `master`.

## 1. main

`main` enthält den gemeinsamen stabilen Stand.

- Änderungen müssen zum betroffenen Projekt passen und dürfen andere Projekte nicht unbeabsichtigt beeinträchtigen.
- Vor der Integration sind die betroffenen Konfigurationen zu validieren und – soweit möglich – zu kompilieren.
- Hardwaretests sind gesondert durchzuführen und zu dokumentieren.
- Ein erfolgreicher Merge ist kein Nachweis eines Hardwaretests.

## 2. Feature-Branches

Einen eigenen Branch verwenden für:

- neue Funktionen,
- größere Umbauten oder Refactorings,
- Änderungen an mehreren Dateien oder Projekten,
- Experimente oder Arbeiten mit noch offenem Lösungsweg,
- eigenständige Dokumentationsüberarbeitungen.

Beispiele:

- `feature/musicbox-library-navigation`
- `feature/musicbox-device-renaming`
- `docs/repository-documentation`

Ablauf:

1. Aktuellen Ausgangsbranch und HEAD prüfen.
2. Feature-Branch vom gewünschten aktuellen Stand erstellen.
3. Änderungen thematisch begrenzt durchführen.
4. Diff und betroffene Dateien prüfen.
5. Passende Konfigurationsprüfungen, Builds und gegebenenfalls Hardwaretests durchführen.
6. Pull Request erstellen und prüfen.
7. Nach erfolgreichem Merge den Feature-Branch löschen, sofern keine weitere Arbeit darauf basiert.

Nicht eingecheckte Änderungen dürfen nicht überschrieben oder versehentlich mitcommittet werden.

## 3. Versionsnummern

Die ESPHome-Projektversion wird in der jeweiligen Projektkonfiguration unter `esphome.project.version` gepflegt und soll den tatsächlichen Entwicklungsstand widerspiegeln.

Für die MusicBox gilt derzeit:

- Bei jedem Commit wird die Patchnummer erhöht – auch auf einem Feature-Branch.
- Beim Merge eines Feature-Branches nach `main` wird die Patchnummer zurückgesetzt und die Minor-Version erhöht.
- Stabile Releases enden auf Patchlevel `.0`.
- Nachträgliche Fehlerkorrekturen erhöhen die Patchnummer.
- Versionsänderungen müssen auf dem Boot-/Info-Bildschirm nachvollziehbar sein, soweit das Projekt diese Anzeige verwendet.

Andere Projekte können eigene Versionsregeln haben. Maßgeblich sind deren Projektdateien und README; MusicBox-Regeln nicht ungeprüft übertragen.

## 4. Git-Tags und Releases

Für MusicBox werden projektbezogene Tags verwendet:

- Tag-Format: `musicbox-v<major>.<minor>`, wenn die Patchnummer `.0` ist.
- Bei Patch-Releases wird die vollständige Versionsnummer verwendet, zum Beispiel `musicbox-v0.4.1`.
- Der abschließende Patchbestandteil `.0` wird im Tag weggelassen, zum Beispiel `musicbox-v0.4` für Version `0.4.0`.
- Release-Titel und Beschreibung orientieren sich an der Projektversion.

Ein Release erst erstellen, wenn der Stand bewusst freigegeben und ausreichend geprüft wurde. Die Projektversion, der Tag und der Release-Inhalt müssen zusammenpassen.

## 5. Direkt auf main oder eigener Branch?

| Änderung | Vorgehen |
|---|---|
| Kleine, risikoarme Korrektur an einer Stelle | Direkt auf `main` möglich |
| Neue Funktion oder mehrere betroffene Dateien | Feature-Branch |
| Größerer Umbau / Refactoring | Feature-Branch |
| Experiment mit offenem Lösungsweg | Feature-Branch |
| Eigenständige Dokumentationsüberarbeitung | Eigener Dokumentations-Branch |

## Kurzfassung

`main` ist der stabile Gesamtstand. Feature-Branches trennen größere oder eigenständige Arbeiten. Versionsnummern und Tags folgen den Regeln des jeweiligen Projekts. Builds und Hardwaretests werden getrennt ausgewiesen.
