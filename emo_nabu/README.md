# EMO Nabu

EMO Nabu ist ein Softwareprojekt für eine EMO-inspirierte, animierte Augenanzeige auf dem vorhandenen Voice-Satellite-Gerät.

Das Projekt verwendet ausschließlich die bereits vorhandene Hardware von `devices/voice_satellite_1.yaml`. Es ist keine neue Hardware vorgesehen.

## Ziel

Ein minimalistisches Gesicht im Stil des EMO-Roboters: Das Gesicht besteht nur aus zwei Augen. Die Mimik entsteht durch Animationen der Augenform und Blickrichtung.

Das vorhandene zweifarbige SSD1306-OLED bietet dafür zwei feste Anzeigebereiche:

- **Gelber Bereich oben (16 Pixel):** reservierter Statusbereich.
- **Blauer/türkiser Bereich unten (48 Pixel):** ausschließlich die animierten Augen.

Die Farbaufteilung ist eine Eigenschaft des verwendeten OLED-Moduls. Der SSD1306-Controller selbst stellt eine monochrome Pixelmatrix bereit; die physische Displayausführung bestimmt, welche Pixel gelb beziehungsweise blau erscheinen.

## Erster Prototyp

Die eigenständige Testkonfiguration `devices/emo_nabu.yaml` übernimmt die Geräte-Substitutions und die ESP32-S3-Basis aus `devices/voice_satellite_1.yaml`.

Sie bindet bewusst nur den Basisbaustein und das benötigte SSD1306-Display ein. Der I²C-Bus wird direkt in der Testkonfiguration deklariert. Die umfangreiche Voice-Satellite-Hardwaredefinition wird nicht eingebunden, da sie neben dem Display auch Audio, Mikrofone, Lautsprecher, LEDs, Tasten und weitere Komponenten deklariert.

Die Animationen werden in zwei Bereiche getrennt:

- `display.yaml` enthält ausschließlich das Zeichnen und die kontinuierliche Bewegung der Augen.
- `main.yaml` wählt den aktiven Gesichtsausdruck. Derzeit geschieht das zufallsgesteuert.
- `modes.h` definiert den gemeinsamen Enum `FaceMode`.

Der Enum-Wert `FaceMode::AUTO` aktiviert die zufällige Auswahl. Andere Werte können von der Projektlogik gesetzt werden, zum Beispiel `id(face_mode) = FaceMode::HAPPY;`. Mit `FaceMode::AUTO` wird wieder auf die automatische Auswahl zurückgeschaltet.

Die derzeitigen Ausdrücke sind:
- neutral mit weichem Blinzeln und langsamer Blickbewegung,
- happy mit zusammengekniffenen Augen,
- überrascht mit großen Augen,
- sleepy mit halb geschlossenen Augen,
- confused mit unterschiedlich hohen Augen,
- wink mit einem geschlossenen Auge.

Die Darstellung liest nur `face_expression`; sie kennt weder den Zufallsgenerator noch die auslösende Projektlogik. Ausdruckswechsel werden displayseitig durch eine kurze, blinzelartige Übergangsanimation geglättet.

Voice Assistant, Wake Word, Mikrofonverarbeitung, Sound, LED-Strip und die Voice-Satellite-Modi sind nicht Bestandteil dieses Prototyps. Die produktive Konfiguration `devices/voice_satellite_1.yaml` bleibt unverändert.

## Hardwarebasis

Referenz ist das vorhandene Gerät:

- Ausgangskonfiguration: `devices/voice_satellite_1.yaml`
- Prototyp-Konfiguration: `devices/emo_nabu.yaml`
- Display: SSD1306, 128 × 64 Pixel, I²C-Adresse 0x3C
- Board: ESP32-S3 DevKitC-1

Die vorhandenen Pin-Substitutions werden beibehalten; nicht benötigte Hardware wird jedoch nicht konfiguriert.

## Entwicklungsregeln

- Die verbindlichen Repository-Regeln in [Arbeitsweise mit AI](../docs/arbeitsweise-mit-ai.md) und [Branch-Strategie](../docs/branch-strategie.md) gelten auch für dieses Projekt.
- Änderungen erfolgen auf einem eigenen Branch und werden per Pull Request integriert.
- Die produktive Konfiguration `devices/voice_satellite_1.yaml` bleibt unangetastet.
- Konfigurationen werden validiert und – soweit möglich – kompiliert. Ein Compile gilt nicht als Hardwaretest.

## Status

Projektstruktur, getrennte Ausdruckssteuerung und erste zufallsgesteuerte Animationen angelegt. Validierung, Compile und Hardwaretest stehen noch aus.
