# Installation: Creality → Spoolman

## CFS-RFID-Package einrichten

Die Automationen verwenden REST-Befehle aus dem Package
[packages/cfs_rfid.yaml](packages/cfs_rfid.yaml).

1. Die Datei nach `<HA config>/packages/cfs_rfid.yaml` kopieren.
2. Sicherstellen, dass Packages in der `configuration.yaml` aktiviert sind:

   ```yaml
   homeassistant:
     packages: !include_dir_named packages
   ```

   Wenn das vorhandene SpoolmanSync-Package bereits unter `packages/` geladen wird,
   ist diese Einbindung normalerweise schon vorhanden. Dann ist an der
   `configuration.yaml` nichts zu ändern.
3. Die bisherigen Definitionen `hufi_spoolman_get_spool` und
   `hufi_spoolman_use_length` aus der `configuration.yaml` entfernen, damit
   dieselben REST-Befehle nicht doppelt definiert sind.
4. Home Assistant neu starten.

Die REST-Befehle heißen `cfs_rfid_spoolman_get_spool` und
`cfs_rfid_spoolman_use_length`. Das automatisch erzeugte
SpoolmanSync-Package bleibt unverändert.

## Read-only-Test bei Filamentwechsel

Die Automation
[automation/creality_spoolman_tray_check.yaml](automation/creality_spoolman_tray_check.yaml)
prüft nach einem CFS-Filamentwechsel, ob Spool-ID, Filamentname und Farbe mit
dem Spoolman-Datensatz übereinstimmen.

1. In Home Assistant **Einstellungen → Automationen & Szenen** öffnen.
2. **Automation erstellen → Neue Automation erstellen** wählen.
3. Im Drei-Punkte-Menü **In YAML bearbeiten** auswählen.
4. Den vollständigen Inhalt von
   [automation/creality_spoolman_tray_check.yaml](automation/creality_spoolman_tray_check.yaml)
   kopieren und einfügen.
5. Speichern und aktivieren.

Der Test ignoriert `Unbekannt` und `Nicht Verfügbar`, wartet nach dem
Filamentwechsel kurz auf die RFID-Daten und fragt anschließend den Spool-Datensatz
in Spoolman ab. Er vergleicht Filamentname und Farbe. Er verändert keinerlei
Daten in Spoolman. Ergebnisse und Fehler erscheinen im Systemprotokoll unter
Logger `creality.spoolman`; Details stehen in den Automations-Traces.

## Verbrauch nach Druckende

Die Automation
[automation/creality_spoolman_usage.yaml](automation/creality_spoolman_usage.yaml)
meldet den Verbrauch nach Druckende nur, wenn Spool-ID, Filamentname und Farbe
mit Spoolman übereinstimmen.

Sie wird ebenfalls separat über **Einstellungen → Automationen & Szenen** angelegt:
Neue Automation erstellen, im Drei-Punkte-Menü **In YAML bearbeiten** wählen,
den vollständigen Dateiinhalt einfügen und speichern.

Die Länge kommt aus `used_material_mm` und wird in Millimetern gebucht.

## Spoolman-Verbindung und Protokoll

Die REST-Befehle verwenden derzeit die Basisadresse `http://jarvis:8000`.
Falls Home Assistant Spoolman unter einer anderen Adresse erreicht, muss die
URL in beiden REST-Befehlen in `cfs_rfid.yaml` angepasst werden.

Aktionen und Fehler erscheinen im Systemprotokoll unter Logger
`creality.spoolman`; Details stehen in den Automations-Traces.
