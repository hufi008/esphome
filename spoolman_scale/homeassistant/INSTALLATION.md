# Installation: Creality → Spoolman

## Automation direkt in Home Assistant anlegen

1. **Einstellungen → Automationen & Szenen** öffnen.
2. **Automation erstellen → Neue Automation erstellen** wählen.
3. Im Drei-Punkte-Menü **In YAML bearbeiten** auswählen.
4. Den vollständigen Inhalt von [automation/creality_spoolman_usage.yaml](automation/creality_spoolman_usage.yaml) kopieren und einfügen.
5. Speichern.

Die YAML-Datei enthält genau eine Automation und kann direkt im Automation-Editor verwendet werden.

## REST-Befehle separat einrichten

Die Automation benötigt zwei REST-Befehle. Ihre Definitionen stehen in
[rest_command.yaml](rest_command.yaml).

Diese Definitionen gehören unter den Schlüssel `rest_command:` in die
Home-Assistant-Konfiguration. Falls dort bereits ein `rest_command:`-Abschnitt
existiert, nur die beiden Befehle darunter ergänzen und keinen zweiten
`rest_command:`-Schlüssel anlegen.

Die aktuell eingetragene Spoolman-Adresse lautet `http://jarvis:8000`.
Falls das nicht die von Home Assistant erreichbare Adresse ist, muss sie in
beiden REST-Befehlen angepasst werden.

Nach Änderung der REST-Konfiguration Home Assistant neu starten bzw. die
Konfiguration neu laden, sofern die verwendete HA-Version das anbietet.

## Wichtige Hinweise

- Die Entity-IDs in der Automation müssen exakt zu deiner Installation passen.
- Die Automation bucht nur, wenn Filamentname und Farbe mit Spoolman übereinstimmen.
- Die Länge kommt aus `used_material_mm` und wird in Millimetern gebucht.
- Aktionen und Fehler erscheinen im Systemprotokoll unter Logger
  `creality.spoolman`; Details stehen in den Automations-Traces.
- Vor dem produktiven Einsatz einen kontrollierten Test durchführen.
