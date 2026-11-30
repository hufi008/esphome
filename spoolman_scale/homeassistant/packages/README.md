# Home Assistant: Creality → Spoolman

## Empfohlene Installation

Die REST-Befehle liegen im eigenen Package
[`creality_spoolman_rest.yaml`](creality_spoolman_rest.yaml).

1. Die Datei nach `<HA config>/packages/creality_spoolman_rest.yaml` kopieren.
2. Packages müssen in der `configuration.yaml` eingebunden sein:

   ```yaml
   homeassistant:
     packages: !include_dir_named packages
   ```

3. Home Assistant neu starten.

Wenn das vorhandene SpoolmanSync-Package bereits unter `packages/` geladen wird,
ist diese Einbindung normalerweise schon vorhanden. Die automatisch erzeugte
Datei `spoolmansync.yaml` bleibt unverändert.

Die Automation `automation/creality_spoolman_usage.yaml` wird separat über
**Einstellungen → Automationen & Szenen** angelegt und bleibt dort bearbeitbar.
Die Installationsschritte stehen in [INSTALLATION.md](../INSTALLATION.md).

## Alternative: vollständiges Package

[`creality_spoolman_usage.yaml`](creality_spoolman_usage.yaml) ist eine ältere,
vollständige Package-Variante, die zusätzlich die Automation enthält. Sie ist
eine Alternative zur UI-verwalteten Automation und sollte nicht gleichzeitig
mit dieser verwendet werden, da sie dieselben REST-Befehle definiert und die
Automation doppelt anlegen würde.

## Spoolman-Verbindung

Die REST-Befehle verwenden derzeit die Basisadresse `http://jarvis:8000`.
Falls Home Assistant Spoolman unter einer anderen Adresse erreicht, muss die
URL in `creality_spoolman_rest.yaml` angepasst werden.
