# Installation: Creality → Spoolman

## Automation direkt in Home Assistant anlegen

1. **Einstellungen → Automationen & Szenen** öffnen.
2. **Automation erstellen → Neue Automation erstellen** wählen.
3. Im Drei-Punkte-Menü **In YAML bearbeiten** auswählen.
4. Den vollständigen Inhalt von [automation/creality_spoolman_usage.yaml](automation/creality_spoolman_usage.yaml) kopieren und einfügen.
5. Speichern.

Die YAML-Datei enthält genau eine Automation und kann direkt im Automation-Editor verwendet werden.

## REST-Befehle als eigenes Package einrichten

Die Automation benötigt zwei REST-Befehle. Ihre Definitionen liegen im Package
[packages/creality_spoolman_rest.yaml](packages/creality_spoolman_rest.yaml).

1. Die Datei nach `<HA config>/packages/creality_spoolman_rest.yaml` kopieren.
2. Sicherstellen, dass Packages in der `configuration.yaml` aktiviert sind:

   ```yaml
   homeassistant:
     packages: !include_dir_named packages
   ```

   Wenn das vorhandene SpoolmanSync-Package bereits unter `packages/` geladen wird,
   ist diese Einbindung normalerweise schon vorhanden. Dann ist an der
   `configuration.yaml` nichts zu ändern.
3. Home Assistant neu starten.

Die REST-Befehle werden damit zusammenhängend in einem eigenen Package geladen.
Die Automation bleibt separat und kann weiterhin über die Home-Assistant-Oberfläche
bearbeitet werden. Das automatisch erzeugte SpoolmanSync-Package wird nicht geändert.

Die aktuell eingetragene Spoolman-Adresse lautet `http://jarvis:8000`.
Falls das nicht die von Home Assistant erreichbare Adresse ist, muss sie in beiden
REST-Befehlen im Package angepasst werden.

## Wichtige Hinweise

- Die Entity-IDs in der Automation müssen exakt zu deiner Installation passen.
- Die Automation bucht nur, wenn Filamentname und Farbe mit Spoolman übereinstimmen.
- Die Länge kommt aus `used_material_mm` und wird in Millimetern gebucht.
- Aktionen und Fehler erscheinen im Systemprotokoll unter Logger
  `creality.spoolman`; Details stehen in den Automations-Traces.
- Vor dem produktiven Einsatz einen kontrollierten Test durchführen.
