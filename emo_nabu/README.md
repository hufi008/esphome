# EMO Nabu

EMO Nabu ist ein Softwareprojekt für eine EMO-inspirierte, animierte Augenanzeige auf dem vorhandenen Voice-Satellite-Gerät.

Das Projekt verwendet ausschließlich die bereits vorhandene Hardware von `devices/voice_satellite_1.yaml`. Es ist keine neue Hardware vorgesehen.

## Ziel

Ein minimalistisches Gesicht im Stil des EMO-Roboters: Das Gesicht besteht nur aus zwei Augen. Die Mimik entsteht durch Animationen der Augenform.

Das vorhandene zweifarbige SSD1306-OLED bietet dafür zwei feste Anzeigebereiche:

- **Gelber Bereich oben (16 Pixel):** reservierter Statusbereich.
- **Blauer/türkiser Bereich unten (48 Pixel):** ausschließlich die animierten Augen.

Die Farbaufteilung ist eine Eigenschaft des verwendeten OLED-Moduls. Der SSD1306-Controller selbst stellt eine monochrome Pixelmatrix bereit; die physische Displayausführung bestimmt, welche Pixel gelb beziehungsweise blau erscheinen.

## Projektaufbau

Die eigenständige Testkonfiguration `devices/emo_nabu.yaml` übernimmt die Geräte-Substitutions und die ESP32-S3-Basis aus `devices/voice_satellite_1.yaml`.

Die Konfiguration bindet den ESP32-S3-Basisbaustein, das SSD1306-Display sowie ausschließlich die für den Voice Assistant benötigte I²S-Hardware ein. Die umfangreiche Voice-Satellite-Hardwaredefinition wird bewusst nicht eingebunden, da sie zusätzlich LEDs, Tasten, Sensoren, Music-Assistant-Wiedergabe und weitere Komponenten deklariert.

Die Animationen werden in zwei Bereiche getrennt:

- `display.yaml` enthält das Zeichnen der Augen. Der Voice-Zustand übersteuert die Mimik: im Idle schlafen die Augen, nach dem Wakeword öffnen sie sich.
- `main.yaml` wählt unabhängig davon den Gesichtsausdruck. Derzeit geschieht das zufallsgesteuert.
- `audio.yaml` enthält nur Mikrofon, Lautsprecher und die beiden I²S-Busse.
- `assistant.yaml` enthält `okay_nabu`, den Home-Assistant-Voice-Assistant und den Lautstärkeregler.
- `modes.h` definiert die getrennten Enums `FaceMode` und `VoiceState`.

Der Enum-Wert `FaceMode::AUTO` aktiviert die zufällige Auswahl. Andere Werte können von der Projektlogik gesetzt werden, zum Beispiel `id(face_mode) = FaceMode::HAPPY;`. Mit `FaceMode::AUTO` wird wieder auf die automatische Auswahl zurückgeschaltet.

Die derzeitigen Ausdrücke sind:
- neutral mit weichem Blinzeln und langsamer Blickbewegung,
- happy mit zusammengekniffenen Augen,
- überrascht mit großen Augen,
- sleepy mit halb geschlossenen Augen,
- confused mit unterschiedlich hohen Augen,
- wink mit einem geschlossenen Auge.

Die Ausdrucksauswahl bleibt unabhängig vom Voice Assistant. Im Zustand `IDLE` zeigt das Display geschlossene Schlafaugen. Für `LISTENING` erscheinen angestrengt zusammengekniffene Augen, für `THINKING` weit aufgerissene Augen. Während `ANSWERING` pulsiert die Augenhöhe sanft und rhythmisch als eigene Sprechanimation. Im Zustand `AWAKE` bleibt die unabhängig gewählte Mimik sichtbar.

Enthalten sind Wakeword-Erkennung, Listening, Verarbeitung und TTS-Antwort über das vorhandene Mikrofon und den Lautsprecher. Die Lautstärke der Sprachausgabe lässt sich über die Home-Assistant-Number-Entität **Sprachlautstärke** einstellen. Der Startwert beträgt 15 %; der zuletzt eingestellte Wert wird wiederhergestellt. Nicht enthalten sind Soundeffekte, LED-Strip, Tasten, Music Assistant und die Voice-Satellite-Modi. Die produktive Konfiguration `devices/voice_satellite_1.yaml` bleibt unverändert.

## Hardwarebasis

Referenz ist das vorhandene Gerät:

- Ausgangskonfiguration: `devices/voice_satellite_1.yaml`
- Prototyp-Konfiguration: `devices/emo_nabu.yaml`
- Display: SSD1306, 128 × 64 Pixel, I²C-Adresse 0x3C
- Board: ESP32-S3 DevKitC-1

Die vorhandenen Pin-Substitutions für Display, INMP441-Mikrofon und MAX98357A-Lautsprecher werden beibehalten. Andere Hardware wie LED-Strip und Tasten wird nicht konfiguriert.

## Entwicklungsregeln

- Die verbindlichen Repository-Regeln in [Arbeitsweise mit AI](../docs/arbeitsweise-mit-ai.md) und [Branch-Strategie](../docs/branch-strategie.md) gelten auch für dieses Projekt.
- Änderungen erfolgen auf einem eigenen Branch und werden per Pull Request integriert.
- Die produktive Konfiguration `devices/voice_satellite_1.yaml` bleibt unangetastet.
- Konfigurationen werden validiert und – soweit möglich – kompiliert. Ein Compile gilt nicht als Hardwaretest.

## Status

Augenanimation und minimale Voice-Assistant-Konfiguration mit getrennter Voice-State-Steuerung und einstellbarer Sprachausgabe-Lautstärke angelegt. ESPHome-Konfigurationsprüfung, Compile und Hardwaretest stehen noch aus.
