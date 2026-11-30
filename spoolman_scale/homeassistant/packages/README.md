# Home Assistant: Creality CFS RFID → Spoolman

## Package

[`cfs_rfid.yaml`](cfs_rfid.yaml) enthält die beiden REST-Befehle:

- `cfs_rfid_spoolman_get_spool`: Spool-Datensatz aus Spoolman lesen.
- `cfs_rfid_spoolman_use_length`: Filamentverbrauch in Millimetern buchen.

Die Datei nach `<HA config>/packages/cfs_rfid.yaml` kopieren. Packages müssen
in `configuration.yaml` eingebunden sein:

```yaml
homeassistant:
  packages: !include_dir_named packages
```

Wenn das vorhandene SpoolmanSync-Package bereits unter `packages/` geladen wird,
ist diese Einbindung normalerweise schon vorhanden. Die automatisch erzeugte
Datei `spoolmansync.yaml` bleibt unverändert.

## Read-only-Test bei Filamentwechsel

Die Automation
[`creality_spoolman_tray_check.yaml`](../automation/creality_spoolman_tray_check.yaml)
wird separat über **Einstellungen → Automationen & Szenen** angelegt und bleibt
dort bearbeitbar. Sie fragt nach einem Filamentwechsel den zugehörigen Spoolman-
Datensatz ab und vergleicht Spool-ID, Filamentname und Farbe. Sie verändert
nichts in Spoolman.

## Verbrauch nach Druckende

Die Automation
[`creality_spoolman_usage.yaml`](../automation/creality_spoolman_usage.yaml)
wird ebenfalls separat über **Einstellungen → Automationen & Szenen** angelegt
und bleibt dort bearbeitbar. Sie verwendet die REST-Befehle aus `cfs_rfid.yaml`
und meldet den Verbrauch nach Druckende nur bei erfolgreichem Abgleich.

## Spoolman-Verbindung

Die REST-Befehle verwenden derzeit die Basisadresse `http://jarvis:8000`.
Falls Home Assistant Spoolman unter einer anderen Adresse erreicht, muss die
URL in `cfs_rfid.yaml` angepasst werden.
