# Akkubox

Die Akkubox ist ein eigenständiges, batteriebetriebenes ESPHome-Sendspin-Gerät mit gegenüber der MusicBox reduziertem Funktionsumfang. Sie ist als separates Projekt organisiert und verwendet eine eigene Hardware- und Funktionskonfiguration.

## Projektstruktur

- `hardware.yaml` – projektspezifische Hardware- und Sensor-/Ausgabedefinitionen.
- `main.yaml` – ESPHome-Projektmetadaten und Funktions-/Ablauflogik.
- `devices/akkubox_2.yaml` – konkrete Geräteidentität, Board-/Pinzuordnung, Substitutionen und Package-Einbindung.
- `common/` – gemeinsam verwendete Bausteine, soweit von der Gerätekonfiguration eingebunden.

Die genaue Hardwareausstattung und Pinbelegung ist der Gerätekonfiguration zu entnehmen. Sie darf nicht aus der MusicBox abgeleitet werden.

## Konfiguration prüfen und kompilieren

Vom Repository-Root aus:

```powershell
esphome config .\devices\akkubox_2.yaml
esphome compile .\devices\akkubox_2.yaml
```

Erforderliche WLAN-, API- und OTA-Secrets müssen lokal bereitgestellt werden. Zugangsdaten gehören nicht ins Repository.

## Entwicklungsregeln

Die Akkubox bleibt ein eigenständiges Projekt. MusicBox-spezifische UI-, Audio- oder Hardwareannahmen dürfen nicht ungeprüft übertragen werden. Allgemeine Regeln zur Zusammenarbeit und zu Änderungen stehen in [Arbeitsweise mit AI](../docs/arbeitsweise-mit-ai.md).
