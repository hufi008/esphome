# Home Assistant: Creality CFS RFID → Spoolman

## Package

[`cfs_rfid.yaml`](cfs_rfid.yaml) enthält die beiden REST-Befehle, welche die
Creality→Spoolman-Automation benötigt:

- `hufi_spoolman_get_spool`: Spool-Datensatz aus Spoolman lesen.
- `hufi_spoolman_use_length`: Filamentverbrauch in Millimetern buchen.

Die Datei nach `<HA config>/packages/cfs_rfid.yaml` kopieren. Packages müssen
in `configuration.yaml` eingebunden sein:

```yaml
homeassistant:
  packages: !include_dir_named packages
```

Wenn das vorhandene SpoolmanSync-Package bereits unter `packages/` geladen wird,
ist diese Einbindung normalerweise schon vorhanden. Die automatisch erzeugte
Datei `spoolmansync.yaml` bleibt unverändert.

## Automation

Die Automation [`automation/creality_spoolman_usage.yaml`](../automation/creality_spoolman_usage.yaml)
wird separat über **Einstellungen → Automationen & Szenen** angelegt und bleibt
dort bearbeitbar. Sie verwendet die REST-Befehle aus `cfs_rfid.yaml`.

Die vollständigen Installationsschritte stehen in
[`INSTALLATION.md`](../INSTALLATION.md).

## Spoolman-Verbindung

Die REST-Befehle verwenden derzeit die Basisadresse `http://jarvis:8000`.
Falls Home Assistant Spoolman unter einer anderen Adresse erreicht, muss die
URL in `cfs_rfid.yaml` angepasst werden.
