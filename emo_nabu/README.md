# EMO Nabu

EMO Nabu ist ein Softwareprojekt für eine EMO-inspirierte, animierte Augenanzeige auf dem vorhandenen Voice-Satellite-Gerät.

Das Projekt verwendet ausschließlich die bereits vorhandene Hardware von `devices/voice_satellite_1.yaml`. Es ist keine neue Hardware vorgesehen.

## Ziel

Ein minimalistisches Gesicht im Stil des EMO-Roboters: Das Gesicht besteht nur aus zwei Augen. Die Mimik entsteht durch Animationen der Augenform und Blickrichtung.

Das vorhandene zweifarbige SSD1306-OLED bietet dafür zwei feste Anzeigebereiche:

- **Gelber Bereich oben:** Statuszeile bleibt erhalten.
- **Blauer/türkiser Bereich unten (48 Pixel):** ausschließlich die animierten Augen.

Die Farbaufteilung ist eine Eigenschaft des verwendeten OLED-Moduls. Der SSD1306-Controller selbst stellt eine monochrome Pixelmatrix bereit; die physische Displayausführung bestimmt, welche Pixel gelb beziehungsweise blau erscheinen.

## Erster Prototyp

Der erste Schritt ist bewusst ein reiner Display-Prototyp:

- Augen blinzeln lassen.
- Blick nach links, rechts und zur Mitte bewegen.
- Eine kurze überraschte beziehungsweise fröhliche Reaktion zeigen.

Voice Assistant, Wake Word, Mikrofonverarbeitung und Audioausgabe sind nicht Bestandteil dieses ersten Prototyps. Die bestehende Voice-Satellite-Konfiguration bleibt unverändert.

## Hardwarebasis

Referenz ist das vorhandene Gerät:

- Konfiguration: `devices/voice_satellite_1.yaml`
- Display: SSD1306, 128 × 64 Pixel, I²C-Adresse 0x3C
- Board: ESP32-S3 DevKitC-1

Pinbelegung, Boarddefinition und tatsächliche Hardware werden aus der bestehenden Konfiguration übernommen und vor einer Implementierung geprüft. Es werden keine neuen Pins oder Hardwarekomponenten angenommen.

## Entwicklungsregeln

- Die verbindlichen Repository-Regeln in [Arbeitsweise mit AI](../docs/arbeitsweise-mit-ai.md) und [Branch-Strategie](../docs/branch-strategie.md) gelten auch für dieses Projekt.
- Änderungen erfolgen auf einem eigenen Branch und werden per Pull Request integriert.
- Die produktive Konfiguration `devices/voice_satellite_1.yaml` bleibt unangetastet, solange kein ausdrücklicher Auftrag etwas anderes festlegt.
- Vor einer Implementierung werden die tatsächlich eingebundenen Display- und Hardwarepakete geprüft. Audio- und Voice-Assistant-Pakete werden nicht versehentlich mit eingebunden.
- Konfigurationen werden validiert und – soweit möglich – kompiliert. Ein Compile gilt nicht als Hardwaretest.

## Status

Projekt angelegt. Der Display-Prototyp ist noch nicht implementiert.
