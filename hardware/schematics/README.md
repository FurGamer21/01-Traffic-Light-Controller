# Schaltplan: Traffic Light Controller

Stand: 8. Dezember 2026, Revision 0.1. Erstellt und geprueft mit KiCad 10.0.8.

## Dateien und Verwendung

- `traffic-light-controller.kicad_pro`: KiCad-Projekt oeffnen.
- `traffic-light-controller.kicad_sch`: editierbarer Schaltplan, ein A4-Blatt.
- [traffic-light-controller.pdf](traffic-light-controller.pdf): PDF-Export.
- `TrafficLight.kicad_sym` und `sym-lib-table`: projektlokale Symbole;
  gemeinsam mit dem Projekt behalten.
- `traffic-light-controller.net.xml`: aus KiCad exportierte Netzliste.
- [erc-report.txt](erc-report.txt): elektrischer Regelcheck.

## Dargestellte Schaltung

U1 bildet ausschliesslich die verwendeten Anschluesse des vorhandenen
NodeMCU ESP-32S V1.1 ab. Die Pinbezeichner GPIO23/22/21/18 und GND sind
logische Boardanschluesse, keine numerische Zuordnung zur Stiftleiste.
Es ist kein Ersatz fuer ein herstellerspezifisches komplettes Board-Pinout.
USB-Anschluss, Spannungsregler, Prozessor und interne Pull-up-Schaltung
werden nicht als eigene Bauteile modelliert. Die USB-Versorgung des
vorhandenen Boards ist im Plan als Hinweis erfasst.

| Signal | Verbindung |
| --- | --- |
| Rot | U1 GPIO23 -> R1 220 Ohm -> D1 Anode; D1 Kathode -> GND |
| Gelb | U1 GPIO22 -> R2 220 Ohm -> D2 Anode; D2 Kathode -> GND |
| Gruen | U1 GPIO21 -> R3 220 Ohm -> D3 Anode; D3 Kathode -> GND |
| Taster | U1 GPIO18 -> SW1 Schliesser -> GND |

Der interne Pull-up an GPIO18 wird durch die Firmware eingeschaltet;
ein externer Pull-up ist nicht Bestandteil des bestaetigten Aufbaus.
SW1 stellt die Schaltfunktion dar, nicht die vier physischen Anschluesse
eines konkreten Tasters. Die rot mit Plus markierte Breadboard-Schiene
wird im bestaetigten Aufbau als GND verwendet; der Plan bezeichnet das
Netz deshalb elektrisch korrekt mit GND.

Quellen: [Pinbelegung](../pinout.md), [Nutzerfotos](../photos/README.md)
und Nutzerbestaetigungen zu Widerstandswerten und Signalverbindungen.
Die Kathoden-an-GND-Beschaltung folgt der dokumentierten Aufbau-Beschreibung;
eine elektrische Messung am Aufbau wurde hier nicht vorgenommen.

## Pruefstand

- KiCad kann die native Datei laden und als PDF sowie XML-Netzliste exportieren.
- ERC mit Fehlern und Warnungen: 0 Fehler, 0 Warnungen, keine manuell
  gesetzten Ausnahmen. Der Bericht nennt die KiCad-Standardpruefungen,
  die standardmaessig nicht aktiviert sind.
- Die exportierte Netzliste wurde unabhaengig gegen alle acht erwarteten
  Netze und acht Komponenten abgeglichen. Die drei LED-Anoden liegen jeweils
  hinter ihrem eigenen 220-Ohm-Widerstand; alle Kathoden und ein Tasterkontakt
  teilen GND. Der andere Tasterkontakt liegt an GPIO18.
- Der einseitige PDF-Export wurde gerendert und visuell geprueft.

Ein fehlerfreier ERC bezieht sich auf das dargestellte Anschlussmodell.
Er bestaetigt keine reale Verdrahtung, LED-Stroeme oder interne
Boardbeschaltung. Keine Footprints zugewiesen; keine PCB-Datei erstellt.
Unbekannte LED-/Tastertypen sowie Widerstandstoleranzen und Belastbarkeit
bleiben in der [Hardware-Uebersicht](../README.md) offen.

## Export und Regelcheck wiederholen

In diesem Ordner ausfuehren, wenn `kicad-cli` im PATH steht:

```powershell
kicad-cli sch export pdf -o traffic-light-controller.pdf traffic-light-controller.kicad_sch
kicad-cli sch export netlist --format kicadxml -o traffic-light-controller.net.xml traffic-light-controller.kicad_sch
kicad-cli sch erc --severity-all --exit-code-violations -o erc-report.txt traffic-light-controller.kicad_sch
```

Nach Aenderungen PDF und Netzliste neu exportieren und den Regelcheck
wiederholen. Beim Weitergeben das gesamte Projekt mit Symbolbibliothek
und Bibliothekstabelle gemeinsam kopieren.
