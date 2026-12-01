# Home Assistant: Creality CFS RFID und Spoolman

Die Home-Assistant-Erweiterung verbindet die RFID-Daten von CFS Box 1 mit Spoolman. Sie besteht aus einer Custom Component, einem Package und zwei Automationen. Die Teile werden getrennt installiert und können unabhängig aktualisiert werden.

## Voraussetzungen

- Home Assistant mit Zugriff auf **Einstellungen → Geräte & Dienste**, **Automationen & Szenen** und die Konfigurationsdateien.
- Creality K2 Plus mit CFS und erreichbarer Drucker-IP.
- Die vorhandenen Entitäten aus der Druckerintegration:
  - vier Filament-Sensoren für Box 1 / Slot 1 bis 4,
  - vier zugehörige Farb-Sensoren,
  - `sensor.k2plus_e3ba_active_filament_slot`,
  - `sensor.k2plus_e3ba_print_status`,
  - `sensor.k2plus_e3ba_used_material_length`.
- Home Assistant muss den Drucker per SSH auf TCP-Port 22 erreichen können.
- Home Assistant muss Spoolman über HTTP erreichen können.

Die hier dokumentierten Entity-IDs entsprechen der aktuellen Konfiguration. Falls die Geräte- oder Entity-IDs in Home Assistant abweichen, müssen die YAML-Automationen entsprechend angepasst werden.

## Installationsreihenfolge

1. [Custom Component installieren](#1-custom-component-cfs_rfid-installieren).
2. [Package installieren](#2-spoolman-package-installieren).
3. [Automationen anlegen](#3-automationen-anlegen).
4. [Installation prüfen](#4-funktion-prüfen).

## 1. Custom Component `cfs_rfid` installieren

Die Integration liest die vollständigen RFID-Daten von CFS Box 1 direkt aus der Datei `tn_data.json` auf dem Drucker. Sie liest nur auf ausdrückliche Anforderung und führt kein regelmäßiges Polling aus.

1. Den Ordner `custom_components/cfs_rfid` aus diesem Repository nach `<HA-Konfiguration>/custom_components/cfs_rfid` kopieren. Der Zielpfad sieht beispielsweise so aus:

   ```text
   /config/custom_components/cfs_rfid/
   ```

2. Home Assistant neu starten.
3. **Einstellungen → Geräte & Dienste → Integration hinzufügen** öffnen.
4. Nach **Creality CFS** suchen.
5. Die IP-Adresse des K2 Plus eingeben.

Beim Einrichten wird die IP-Adresse gespeichert. Es wird dabei noch keine SSH-Verbindung zum Drucker aufgebaut. Der SSH-Zugriff erfolgt erst beim Aufruf des Aktualisierungsdienstes.

Die Integration liest:

```text
/mnt/UDISK/creality/userdata/box/tn_data.json
```

Der Zugriff erfolgt per SSH als Benutzer `root`. Die aktuell unterstützte Firmware-Zugangsdaten-Konfiguration ist in der Integration hinterlegt; ein Passwort muss nicht in Home Assistant eingetragen werden.

### Sensoren und Dienst

Es werden vier Textsensoren für CFS Box 1 angelegt:

- `sensor.k2plus_e3ba_cfs_box_1_slot_1_rfid`
- `sensor.k2plus_e3ba_cfs_box_1_slot_2_rfid`
- `sensor.k2plus_e3ba_cfs_box_1_slot_3_rfid`
- `sensor.k2plus_e3ba_cfs_box_1_slot_4_rfid`

Jeder Sensor liefert den vollständigen, unveränderten RFID-String aus `base_data.T1.vender[A-D]`. Auch der Firmwarewert `-1` wird unverändert ausgegeben. Die Felder werden nicht dekodiert oder umgeschrieben. CFS Boxen 2 bis 4 werden nicht ausgewertet.

Die Sensoren werden durch den Dienst `creality_cfs.refresh_rfid` aktualisiert. Der Dienst liest die RFID-Daten direkt vom Drucker und liefert die frisch gelesenen Werte als Antwort zurück. Es ist keine zusätzliche Wartezeit erforderlich.

Manueller Test unter **Entwicklerwerkzeuge → Aktionen**:

```yaml
action: creality_cfs.refresh_rfid
```

Die Dienstantwort enthält den Aktualisierungszeitpunkt und die vier RFID-Werte unter `boxes.box_1.slot_1` bis `slot_4`. Bei einem SSH-, Authentifizierungs- oder JSON-Fehler schlägt der Dienstaufruf fehl; die zuletzt erfolgreich gelesenen Sensorwerte bleiben erhalten.

Die Python-Abhängigkeit `asyncssh==2.21.0` wird von Home Assistant anhand der Manifest-Datei der Integration installiert.

## 2. Spoolman-Package installieren

Das Package [`packages/cfs_rfid.yaml`](packages/cfs_rfid.yaml) stellt bereit:

- `rest_command.cfs_rfid_spoolman_get_spool` – liest einen Spool-Datensatz aus Spoolman.
- `rest_command.cfs_rfid_spoolman_use_length` – bucht eine Filamentlänge in Millimetern als Verbrauch.
- `input_text.creality_spoolman_last_print_id` – merkt sich die zuletzt verarbeitete Drucksession, damit dieselbe Session nicht doppelt gebucht wird.

Installation:

1. Den Ordner `packages` im Home-Assistant-Konfigurationsverzeichnis anlegen, falls er noch nicht existiert.
2. `packages/cfs_rfid.yaml` aus diesem Repository nach `<HA-Konfiguration>/packages/cfs_rfid.yaml` kopieren.
3. Sicherstellen, dass Packages in der `configuration.yaml` eingebunden sind.

   Falls noch kein Package-Include existiert, unter dem bestehenden obersten `homeassistant:`-Abschnitt ergänzen:

   ```yaml
   homeassistant:
     packages: !include_dir_named packages
   ```

   Gibt es bereits einen `homeassistant:`-Abschnitt oder eine Package-Einbindung, keinen zweiten Abschnitt anlegen. Die vorhandene Konfiguration entsprechend ergänzen und bestehende Packages beibehalten.

4. In `cfs_rfid.yaml` die beiden Spoolman-URLs anpassen, falls Spoolman nicht unter `http://jarvis:8000` erreichbar ist.
5. Die Home-Assistant-Konfiguration prüfen und Home Assistant neu starten.

Das Package legt den Helfer für die Drucksession selbst an. Ein zusätzlicher `input_text`-Helfer in der UI ist nicht erforderlich.

## 3. Automationen anlegen

Beide Automationen liegen als einzelne YAML-Dateien unter [`automation/`](automation/). Sie werden in Home Assistant über die UI angelegt und bleiben dort bearbeitbar.

Für jede Automation:

1. **Einstellungen → Automationen & Szenen** öffnen.
2. **Automation erstellen** wählen.
3. Im Menü der neuen Automation **Als YAML bearbeiten** öffnen.
4. Den vollständigen Inhalt der jeweiligen Datei aus diesem Repository einsetzen.
5. Speichern und die Automation aktivieren.

Die Dateien enthalten jeweils eine einzelne Automation als YAML-Mapping. Beim Einfügen in den YAML-Editor der einzelnen Automation keinen zusätzlichen Listenstrich (`-`) vor `alias:` setzen.

### CFS-/Spoolman-Abgleich nach Filamentwechsel

Datei: [`automation/creality_cfs_rfid_spoolman_check.yaml`](automation/creality_cfs_rfid_spoolman_check.yaml)

Die Automation reagiert auf Zustandsänderungen der vier Filament-Sensoren von CFS Box 1. Sie startet den Abgleich nur bei einem Übergang von `unknown` zu einem gültigen Filamentnamen. Dadurch werden reine Attributänderungen und der normale Start des Druckers (`unavailable` → Filamentname) ignoriert.

Anschließend liest sie die aktuellen RFID-Daten über `creality_cfs.refresh_rfid`, extrahiert die sechsstellige Spoolman-ID und vergleicht:

- Spool-ID aus dem RFID-Datensatz,
- Filamentprofil nach den definierten Profil-Ausnahmen,
- Filamentfarbe.

Die Automation ist read-only: Sie ändert keine Daten in Spoolman. Abweichungen und erfolgreiche Prüfungen werden im Systemprotokoll unter dem Logger `creality.spoolman` protokolliert.

### Verbrauch nach Druckende an Spoolman melden

Datei: [`automation/creality_cfs_rfid_spoolman_usage.yaml`](automation/creality_cfs_rfid_spoolman_usage.yaml)

Die Automation reagiert auf den Wechsel von `printing` zu `completed`. Sie ermittelt den aktiven CFS-Slot, liest die aktuellen RFID-Daten direkt vom Drucker und prüft Spool-ID, Filamentprofil und Farbe gegen Spoolman.

Nur wenn alle Prüfungen erfolgreich sind und ein positiver Verbrauchswert vorliegt, wird der Verbrauch gebucht. Der Creality-Sensor liefert die verbrauchte Länge in Zentimetern; die Automation rechnet für die Spoolman-API in Millimeter um.

Die zuletzt verarbeitete Drucksession wird im Package-Helfer gespeichert, um eine doppelte Verarbeitung derselben Session zu verhindern. Fehler und erfolgreiche Buchungen werden im Systemprotokoll unter `creality.spoolman` protokolliert.

## 4. Funktion prüfen

1. In **Entwicklerwerkzeuge → Aktionen** den Dienst `creality_cfs.refresh_rfid` manuell ausführen. Die Antwort muss die vier RFID-Werte aus Box 1 enthalten.
2. Prüfen, ob die vier RFID-Textsensoren nach dem Dienstaufruf aktualisiert sind.
3. Die Spoolman-REST-Befehle durch einen Test der Automationen bzw. über die Automations-Traces prüfen.
4. Einen tatsächlichen Filamentwechsel durchführen und den Trace der Abgleich-Automation kontrollieren.
5. Nach einem abgeschlossenen Druck den Trace der Verbrauchsautomation sowie den Spoolman-Verbrauch prüfen.

Die Automationen schreiben ihre Meldungen mit dem Logger `creality.spoolman` ins Home-Assistant-Systemprotokoll.

## Verzeichnisübersicht

- `custom_components/cfs_rfid/` – Home-Assistant-Integration für den direkten RFID-Abruf.
- `packages/cfs_rfid.yaml` – Spoolman-REST-Befehle und Session-Helfer.
- `automation/creality_cfs_rfid_spoolman_check.yaml` – read-only Abgleich nach Filamentwechsel.
- `automation/creality_cfs_rfid_spoolman_usage.yaml` – Verbrauchsbuchung nach Druckende.
