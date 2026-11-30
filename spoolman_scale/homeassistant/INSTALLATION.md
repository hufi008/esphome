# Installation: Creality → Spoolman

## Automation direkt in Home Assistant anlegen

1. **Einstellungen → Automationen & Szenen** öffnen.
2. **Automation erstellen → Neue Automation erstellen** wählen.
3. Im Drei-Punkte-Menü **In YAML bearbeiten** auswählen.
4. Den vollständigen Inhalt von [automation/creality_spoolman_usage.yaml](automation/creality_spoolman_usage.yaml) kopieren und einfügen.
5. Speichern.

Die YAML-Datei enthält genau eine Automation und kann direkt im Automation-Editor verwendet werden.

## CFS-RFID-Package einrichten

Die Automation benötigt zwei REST-Befehle. Diese liegen zusammen im Package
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

Die REST-Befehle heißen nun `cfs_rfid_spoolman_get_spool` und
`cfs_rfid_spoolman_use_length`. Sie werden damit im eigenen CFS-RFID-Package
geladen. Die Automation bleibt separat und kann weiterhin über die
Home-Assistant-Oberfläche bearbeitet werden. Das automatisch erzeugte
SpoolmanSync-Package bleibt unverändert.

Die aktuell eingetragene Spoolman-Adresse lautet `http://jarvis:8000`.
Falls das nicht die von Home Assistant erreichbare Adresse ist, muss die URL in
beiden REST-Befehlen in `cfs_rfid.yaml` angepasst werden.

## Wichtige Hinweise

- Die Entity-IDs in der Automation müssen exakt zu deiner Installation passen.
- Die Automation bucht nur, wenn Filamentname und Farbe mit Spoolman übereinstimmen.
- Die Länge kommt aus `used_material_mm` und wird in Millimetern gebucht.
- Aktionen und Fehler erscheinen im Systemprotokoll unter Logger
  `creality.spoolman`; Details stehen in den Automations-Traces.
- Vor dem produktiven Einsatz einen kontrollierten Test durchführen.
