# Branch-Strategie für das ESPHome-Repository

Diese Regeln legen fest, wie wir künftig mit Branches, Integration und Releases im Repository `hufi008/esphome` arbeiten.

## Grundprinzip

- `main` ist der gemeinsame, stabile Gesamtstand aller aktiv gepflegten Projekte.
- Feature-Branches dienen der zeitlich begrenzten Entwicklung neuer Funktionen und größerer Änderungen.
- Releases markieren bewusst abgeschlossene und getestete Versionsstände.
- `master` bleibt vorläufig als Altbestand erhalten, bis die noch fehlenden Inhalte in die neue Struktur überführt wurden.

## 1. `main` – stabiler Gesamtstand

`main` enthält die integrierten und gemeinsam nutzbaren Projektstände.

Regeln:

- Alle aktiv gepflegten Projekte sollen aus `main` kompilierbar sein.
- Änderungen werden erst nach erfolgreicher Prüfung und – bei größeren Arbeiten – nach erfolgreichem Test integriert.
- `main` ist kein Ort für längere, unfertige Entwicklungsarbeiten.
- Kleine, risikoarme Korrekturen können direkt auf `main` erfolgen.

## 2. Feature-Branches – Entwicklung neuer Funktionen

Für neue Funktionen, Erweiterungen und größere Umbauten wird ein temporärer Feature-Branch angelegt.

Beispiele:

- `feature/spoolman-auto-select`
- `feature/voice-satellite-new-display`
- `feature/saurons-auge-animation`

Ablauf:

1. Feature-Branch von `main` erstellen.
2. Funktion dort entwickeln.
3. Betroffene Projekte kompilieren.
4. Änderungen praktisch testen, soweit das bei der Funktion erforderlich ist.
5. Pull Request nach `main` erstellen und prüfen.
6. Nach erfolgreichem Merge den Feature-Branch löschen.

Feature-Branches sind Arbeitsbereiche auf Zeit und keine dauerhaften Projektzweige.

**Wichtig:** Vor dem Löschen sicherstellen, dass alle relevanten Änderungen in `main` angekommen sind. Ein erfolgreicher Merge ersetzt nicht den erforderlichen Funktionstest.

## 3. Releases – fertige Versionsstände

Ein Release steht für einen bewusst festgelegten, abgeschlossenen Versionsstand.

Regeln:

- Releases werden nur für fertige und ausreichend getestete Stände erstellt.
- Entwicklungszwischenstände und unfertige Integrationen bekommen kein Release.
- Ein Release erhält eine nachvollziehbare Versionsnummer und passende Beschreibung.
- Ein Release ist kein Ersatz für einen Entwicklungs-Branch.

## 4. `master` – vorläufiger Altbestand

`master` bleibt vorerst bestehen, weil noch nicht alle Inhalte in die neue Repository-Struktur überführt wurden. Insbesondere die Musicbox-Arbeiten müssen zu einem späteren Zeitpunkt noch portiert werden.

Bis dahin:

- `master` nicht löschen.
- Keine reguläre Weiterentwicklung neuer Funktionen auf `master` beginnen.
- Fehlende Altbestände bei Bedarf gezielt daraus übernehmen.
- Erst nach abgeschlossener Prüfung und Überführung entscheiden, ob `master` gelöscht werden kann.

## 5. Wann ist ein eigener Branch sinnvoll?

Einen Feature-Branch verwenden bei:

- neuen Funktionen oder größeren Erweiterungen,
- Änderungen, die mehrere Dateien oder Projekte betreffen,
- größeren Umbauten oder Refactorings,
- Experimenten, bei denen noch offen ist, ob der Ansatz übernommen wird.

Direkt auf `main` arbeiten ist in Ordnung bei kleinen, überschaubaren und risikoarmen Korrekturen.

## Kurzfassung

| Bereich | Zweck | Lebensdauer |
|---|---|---|
| `main` | Stabiler, integrierter Gesamtstand | dauerhaft |
| `feature/*` | Entwicklung und Test einer Änderung | temporär; nach Merge löschen |
| Releases/Tags | Markierung fertiger Versionen | dauerhaft, solange relevant |
| `master` | Noch benötigter Altbestand | vorläufig behalten |

**Leitsatz:** `main` ist der stabile gemeinsame Stand. Feature-Branches sind temporäre Entwicklungsarbeitsbereiche. Releases markieren fertige Versionen.
