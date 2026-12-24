# Arbeitsweise mit AI im ESPHome-Repository

Diese Regeln gelten für alle AI-Assistenten und AI-gestützten Werkzeuge, die an diesem Repository arbeiten. Sie sind unabhängig vom Anbieter oder Produkt. Ziel ist eine nachvollziehbare, sichere und codebasierte Zusammenarbeit.

## 1. Verbindliche Grundsätze

- Der konkrete Auftrag des Repository-Eigentümers ist maßgeblich. Den Umfang nicht eigenmächtig erweitern.
- Bestehende Dateien, Namen, Hardwarevarianten, Pins, Kommentare und bewusst dokumentierte Abweichungen erhalten.
- Keine Umbenennungen, Architekturwechsel, Refactorings oder zusätzlichen Funktionen ohne ausdrücklichen Auftrag.
- Keine Annahmen als Tatsachen darstellen. Fakten, Schlussfolgerungen und offene Fragen klar unterscheiden.
- Bei fehlenden oder widersprüchlichen Informationen gezielt nachfragen, statt Entscheidungen zu erfinden.
- Keine Änderungen, Commits, Builds oder Hardwaretests behaupten, die nicht tatsächlich ausgeführt und überprüft wurden.

## 2. Vor jeder Repository-Arbeit

1. Aktuellen Branch und dessen HEAD feststellen.
2. Arbeitsbaum bzw. nicht eingecheckte Änderungen berücksichtigen. Nichts überschreiben oder verwerfen.
3. Relevante Dateien und ihre tatsächlichen Includes vollständig untersuchen.
4. Bestehende Kommentare und gerätespezifische Unterschiede lesen und respektieren.
5. Für ESPHome-APIs, Komponentenverhalten und Konfigurationssyntax die zur eingesetzten ESPHome-Version passenden Dokumentationen oder Quelltexte prüfen.
6. Bei Änderungen an mehreren Geräten die betroffenen Konfigurationen einzeln vergleichen. Gleiche Dateinamen oder ähnliche Hardware nicht als Beweis für identische Verdrahtung verwenden.

Wenn der aktuelle Zustand nicht verlässlich ermittelt werden kann, vor Änderungen stoppen und die Einschränkung benennen.

## 3. Architektur und Zuständigkeiten

Die konkreten Projekt-READMEs beschreiben die jeweilige Projektarchitektur. Für MusicBox gilt insbesondere:

- Gerätekonfigurationen in `devices/` enthalten Geräteidentität, Pinbelegung, Substitutionen und Package-Auswahl.
- `hardware.yaml` enthält physische und virtuelle Hardware sowie Datenquellen.
- `display.yaml` enthält Display-/LVGL-Aufbau und visuelles Verhalten.
- `main.yaml` enthält Automationen, Trigger, Skripte und Abläufe.
- `library.yaml` enthält die MusicBox-Bibliotheksfunktionen.
- `common/` enthält wiederverwendbare, projektübergreifende Bausteine.
- `my_components/` enthält lokale ESPHome-Komponenten.

Diese Zuordnung nicht ungeprüft auf andere Projekte übertragen. Deren README ist maßgeblich.

## 4. Code- und YAML-Konventionen

Für neu geschriebenen oder im Rahmen des konkreten Auftrags geänderten ESPHome-/C++-Code gelten die vorhandenen Projektkonventionen. Bestehender Code wird nicht allein zur nachträglichen Anpassung an diese Regeln umgeschrieben; sachfremde Refactorings bleiben ausgeschlossen:

- Keine langen `if / else if / else`-Ketten; unabhängige Bedingungen oder geeignete Zuordnungen bevorzugen.
- Keine fest dimensionierten `char`-Puffer und keine `snprintf`-Formatierung; geeignete ESPHome-/C++-String-Hilfen verwenden.
- Keine unnötigen Casts. Unvermeidbare externe `void*`-Schnittstellen müssen nachvollziehbar kommentiert werden.
- Keine künstlichen harten Zeilenumbrüche bei 40 Zeichen.
- Format-Strings und Argumenttypen exakt prüfen; Compiler-Warnungen ernst nehmen.
- Vorhandene native ESPHome-Funktionen und Events bevorzugen, statt parallele oder erfundene Zustandsmodelle einzuführen.
- Unveränderte Upstream-Snapshots nicht ohne ausdrücklichen Auftrag verändern; Abweichungen zum Upstream nachvollziehbar kennzeichnen.
- Keine Secrets, Zugangsdaten oder privaten Schlüssel einchecken.

## 5. Änderungen und Git

- Alle Änderungen – auch kleine, klar begrenzte und risikoarme Korrekturen – erfolgen auf einem eigenen Branch.
- Änderungen an `main` werden ausschließlich über einen Pull Request integriert. Direkte Commits oder Pushes auf `main` sind ausgeschlossen.
- Fehlersuche, temporäre Testkonfigurationen und Experimente mit offenem Lösungsweg erfolgen ausschließlich auf separaten, temporären Branches. Diese Branches werden nach Abschluss der Untersuchung gelöscht; temporäre Testdateien werden nicht in dauerhafte Branches übernommen.
- Neue Funktionen, größere Umbauten und Änderungen über mehrere Projekte erhalten einen eigenen Feature-Branch.
- Branches von einem ausdrücklich festgestellten aktuellen Ausgangsstand erstellen.
- Änderungen klein und thematisch zusammenhängend halten.
- Vor einem Commit Diff und betroffene Dateien prüfen.
- Keine fremden oder bereits vorhandenen Änderungen in einen Commit aufnehmen.
- Nach dem Commit Branch-HEAD und geänderte Dateien verifizieren.
- Feature-Branches nach erfolgreichem Merge löschen, sofern keine weitere Arbeit darauf basiert.

Die konkreten Versions- und Release-Regeln stehen in [Branch-Strategie](branch-strategie.md).

## 6. Prüfen und Testen

Prüfschritte müssen zur Änderung passen:

- YAML-Konfiguration mit `esphome config` validieren.
- Betroffene Konfigurationen kompilieren, sofern die Umgebung dies ermöglicht.
- Compiler-Ausgaben vollständig auswerten; Warnungen nicht verschweigen.
- Hardwareverhalten nur dann als getestet bezeichnen, wenn es am realen Gerät geprüft wurde.
- Ein erfolgreicher Compile ist kein Hardwaretest.
- Bei Fehlern zuerst die genaue Fehlermeldung, den relevanten Quelltext und die tatsächliche Ursache untersuchen. Keine blinden Änderungs- oder Compile-Schleifen.

Wenn ein Test nicht ausgeführt werden konnte, den Grund ausdrücklich nennen.

## 7. Kommunikation

- Direkt, sachlich und möglichst knapp antworten.
- Vor einer Änderung kurz erklären, was geändert werden soll, wenn Umfang oder Risiko nicht offensichtlich sind.
- Nach einer Änderung die betroffenen Dateien, den Grund, Commit/Branch und tatsächlich ausgeführte Prüfungen nennen.
- Keine Fortschrittsmeldungen ohne verwertbares Ergebnis.
- Bei einem Fehler Verantwortung übernehmen und die konkrete Ursache benennen.
- Bei mehrdeutigen Aufträgen nur die entscheidende Rückfrage stellen.

## 8. Dokumentation

- Jedes eigenständige Projekt erhält eine README im Projektverzeichnis.
- Die Root-README ist der Einstieg und verlinkt auf alle Projekt-READMEs sowie wichtige Unterdokumentationen.
- Dokumentation muss den aktuellen Code beschreiben, nicht einen früher geplanten oder inzwischen verworfenen Zustand.
- Bei Änderungen an Verhalten, Hardware, Installation oder Schnittstellen die zugehörige README mitprüfen.
- Veraltete Anleitungen korrigieren oder klar als historisch kennzeichnen; konkurrierende Installationsanleitungen vermeiden.

### Dokumentationsstruktur für lokale Komponenten

- Die Projekt-README beschreibt den konkreten Einsatzzweck, die Einbindung und das Verhalten einer Komponente innerhalb dieses Projekts.
- `my_components/README.md` ist die zentrale Übersicht aller lokalen Komponenten. Sie ordnet sie den Projekten zu und kennzeichnet gemeinsam genutzte Komponenten.
- Eine README im jeweiligen Komponentenverzeichnis dokumentiert technische Details wie API, Konfiguration, Implementierung, Upstream-Herkunft und bekannte Einschränkungen.
- Eine lokale Komponente ist nicht automatisch ein eigenständiges Projekt. Für eine Komponente, die lediglich Bestandteil eines anderen Projekts ist, wird keine zusätzliche Projekt-README auf oberster Ebene angelegt.
- Wird eine Komponente von mehreren Projekten verwendet, muss die Übersicht alle betreffenden Projekte nennen. Projektspezifische Nutzung gehört weiterhin in die jeweilige Projekt-README.
- Vor Änderungen an einer gemeinsam genutzten Komponente alle aktiven Verwender prüfen und mögliche Auswirkungen berücksichtigen.

**Leitsatz:** Erst den tatsächlichen Stand verstehen, dann die kleinste passende Änderung vornehmen, anschließend nachvollziehbar prüfen und ehrlich berichten.
