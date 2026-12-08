# Hardware: Traffic Light Controller

Stand: 8. Dezember 2026. Schritt 13 ist begonnen. Die softwareseitige
Pinbelegung und die vorhandenen Aufbau-Angaben sind dokumentiert. Die vier Signalverbindungen und die verwendete GND-Schiene sind vom Nutzer durch Leitungsverfolgung bestaetigt.
Drei aktuelle Nutzerfotos sind hinterlegt und ausgewertet. Die vollstaendige
Bauteilidentifikation und elektrische Bestaetigung sind noch offen.

## Dokumente

- [Stueckliste](bom.csv): Bauteile, Mengen und offene Spezifikationen.
- [Pinbelegung](pinout.md): GPIOs, Aktivpegel und beschriebene Verkabelung.
- [Datenblaetter und Herstellerunterlagen](datasheets/README.md).
- [Aufbau-Fotos und benoetigte Ansichten](photos/README.md).
- [Schaltplan](schematics/README.md): KiCad-Projekt und gepruefter PDF-Export, Revision 0.1.

## Herkunft der Angaben

| Quelle | Inhalt und Nachweisstatus |
| --- | --- |
| Q1: Nutzerangabe in diesem Chat, 08.12.2026 | Boardbeschriftung: `node mcu esp32s`. Dokumentierte Bezeichnung: NodeMCU ESP32S. Hersteller und Revision sind daraus nicht eindeutig bestimmbar. |
| Q2: Frueherer Chat [Embedded Kits Sammeln](chatgpt-conversation://6b156377-47b4-83eb-8282-61df737e260e), Abschnitt Projektuebergabe | SunFounder ESP32 Ultimate Starter Kit, je eine rote/gelbe/gruene LED mit je 220 Ohm, LED-Kathoden an GND, Taster GPIO 18 gegen GND, Plus-Schiene als GND. Es handelt sich um eine bisherige Chat-Zusammenfassung, nicht um eine aktuelle Messung oder unabhaengige Bauteilidentifikation. |
| Q3: [traffic_light.c](../firmware/main/traffic_light.c) und [button.c](../firmware/main/button.c), Firmware-Basis `3096467` | GPIO 23/22/21 als LED-Ausgaenge; GPIO 18 als Eingang mit internem Pull-up. Belegt die Softwarekonfiguration, nicht die reale Verkabelung. |
| Q5: [Nutzerfotos IMG_0872 bis IMG_0874](photos/README.md), erhalten am 08.12.2026 | Sichtbar: Boardaufdruck `NodeMCU`, `ESP-32S`, `V1.1`; Modulschirm mit `ESP-32`; drei LEDs und drei axiale Widerstaende, ein Taster, ein Breadboard, sechs Steckleitungen und ein angeschlossenes USB-Kabel. Keine Durchgangs- oder Widerstandsmessung. |
| Q6: Nutzerbestaetigung in diesem Chat, 08.12.2026 | Alle drei eingesetzten LED-Vorwiderstaende haben laut Bauteilauswahl jeweils 220 Ohm. Keine Messung; Toleranz und Belastbarkeit bleiben offen. |
| Q7: Nutzerbestaetigung in diesem Chat, 08.12.2026 | Auf die Frage nach dem Endpunkt der Board-GND-Leitung antwortete der Nutzer mit Plus. Die rot mit Plus markierte Schiene wird als GND verwendet. Keine elektrische Messung berichtet. |
| Q8: Nutzerbestaetigung in diesem Chat, 08.12.2026 | Nach Aufforderung zur Leitungsverfolgung alle vier Signalverbindungen bestaetigt: Rot ueber 220 Ohm an GPIO 23, Gelb ueber 220 Ohm an GPIO 22, Gruen ueber 220 Ohm an GPIO 21 und Taster zwischen GPIO 18 und GND. Keine elektrische Messung berichtet. |
| Q9: esptool 5.7.0, flash-id ueber COM4, 08.12.2026 | ESP32-D0WD-V3, Revision v3.1, 40-MHz-Quarz, 4 MB Flash erkannt (JEDEC-Herstellerkennung 20, Device 4016). Kein Nachweis fuer Boardhersteller oder komplette Modul-Teilenummer. |
| Q4: Herstellerunterlagen unter [datasheets](datasheets/README.md) | Allgemeine technische Referenzen. Kit-Unterlagen identifizieren nicht automatisch die tatsaechlich eingesetzte Boardrevision oder diskrete Bauteile. |

## Bauteilauswahl und Begruendung

| Bauteil | Begruendung fuer dieses Projekt | Noch offener Nachweis |
| --- | --- | --- |
| NodeMCU ESP32S | Vorhandenes Board; mit der bestehenden ESP-IDF-/FreeRTOS-Anwendung genutzt. Vier GPIO-Signale bilden die benoetigten Ein-/Ausgaenge. WLAN/Bluetooth werden fuer die Ampel nicht benoetigt. | Hersteller und genaue Modul-Teilenummer; Boardrevision V1.1 ist fotografisch lesbar, Modulschirm traegt ESP-32 |
| Rote, gelbe und gruene LED | Die drei Ampelfarben stellen die FSM-Zustaende unmittelbar sichtbar dar. Rot-Gelb entsteht durch gleichzeitiges Einschalten zweier LEDs. | Bauform, Teilenummern, Durchlassspannungen und zulaessige Stroeme |
| Je 220 Ohm pro LED | Vom Nutzer bestaetigte 220-Ohm-Bauteilauswahl zur Strombegrenzung. Ein eigener Serienwiderstand pro Farbe ermoeglicht getrennte LED-Zweige. | Toleranz und Belastbarkeit offen; Dimensionierung anhand realer LED-/GPIO-Daten pruefen |
| Mechanischer Taster | Einfache manuelle Zyklusanfrage. Der interne Pull-up erzeugt im Code den Ruhezustand High; Druecken gegen GND ergibt Low. Entprellung erfolgt in Software. | Exakter Typ und Kontaktbelegung |
| Breadboard und Steckleitungen | Der vorhandene Versuchsaufbau laesst sich ohne Loeten aendern und fuer das Portfolio nachvollziehbar fotografieren. | Steckpositionen und Massefuehrung elektrisch bestaetigen; sechs Steckleitungen auf Foto erfasst |

Der Nutzer hat fuer R1 bis R3 jeweils 220 Ohm als Bauteilauswahl bestaetigt.
Diese Angabe ist kein Messwert und keine
abgeschlossene elektrische Dimensionierung. Fuer deren Nachweis werden
LED-Daten, tatsaechlicher GPIO-Ausgangspegel und Widerstandstoleranzen
benoetigt. Fehlende Angaben werden nicht durch Werte aehnlicher Bauteile ersetzt.

## Offene Angaben fuer den Abschluss von Schritt 13

- Hersteller und genaue Modul-Teilenummer fuer die Datenblattzuordnung ermitteln.
  Fotografisch bestaetigt sind NodeMCU ESP-32S V1.1 und der Schirmaufdruck ESP-32.
- Vorhandene [Aufbau-Fotos](photos/README.md) um gut lesbare
  Widerstands-/Tasterdetails ergaenzen, soweit fuer die offenen Nachweise noetig.
- Widerstandstoleranz und Belastbarkeit sowie LED-/Tastertypen anhand
  Bauteil-/Kit-Unterlagen ergaenzen; unbekannte Spezifikationen bleiben offen.
- USB-Kabel ist angeschlossen; Versorgungspfad und GND-Schiene elektrisch
  bestaetigen. Fotozaehlung: sechs Steckleitungen und ein USB-Kabel.

Bis dahin ist diese Dokumentation ein nachvollziehbarer Zwischenstand.
