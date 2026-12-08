# Pinbelegung

Stand: 8. Dezember 2026. Boardbezeichnung laut Nutzer und Foto: **NodeMCU ESP-32S V1.1**.
Die GPIO-Nummern unten stammen aus dem aktuellen Firmwarecode und stimmen
mit der Aufbau-Beschreibung im bisherigen Chat ueberein. Die aktuellen Fotos
zeigen die Komponenten und Teile der Leitungsfuehrung. Wegen verdeckter
Steckstellen ist keine vollstaendige GPIO-zu-Bauteil-Pruefung moeglich;
eine Durchgangsmessung wurde nicht durchgefuehrt.
GPIO-Nummern sind keine fortlaufenden physischen Steckplatznummern.

Der Nutzer hat am 08.12.2026 nach der Aufforderung zur Leitungsverfolgung
alle vier Signalverbindungen bestaetigt: Rot ueber 220 Ohm an GPIO 23,
Gelb ueber 220 Ohm an GPIO 22, Gruen ueber 220 Ohm an GPIO 21 und
Taster zwischen GPIO 18 und GND. Dies ist eine Nutzerbestaetigung;
eine elektrische Durchgangsmessung wurde nicht berichtet.

| Signal | GPIO | Richtung / Aktivpegel | Bauteil | Beschaltung laut Aufbau-Beschreibung und Nutzerbestaetigung |
| --- | --- | --- | --- | --- |
| Rot | 23 | Ausgang, High = an | D1, R1 | GPIO -> eigener 220-Ohm-Serienwiderstand -> LED-Anode; Kathode an GND |
| Gelb | 22 | Ausgang, High = an | D2, R2 | GPIO -> eigener 220-Ohm-Serienwiderstand -> LED-Anode; Kathode an GND |
| Gruen | 21 | Ausgang, High = an | D3, R3 | GPIO -> eigener 220-Ohm-Serienwiderstand -> LED-Anode; Kathode an GND |
| Taster | 18 | Eingang, Low = gedrueckt | SW1 | Taster zwischen GPIO und GND; interner Pull-up aktiviert |
| Gemeinsame Masse | GND | Bezugspotential | Board, LEDs, Taster | Gemeinsames GND-Netz; kein frei waehlbarer GPIO |

D1 bis D3, R1 bis R3 und SW1 sind Dokumentationsreferenzen fuer die
[Stueckliste](bom.csv) und den spaeteren Schaltplan. Sie sind keine
abgelesenen Bauteilaufdrucke. Die Reihenfolge von LED und Widerstand in
einem Serienzweig ist elektrisch austauschbar; die genaue Steckposition
ist teilweise auf [IMG_0872.JPG](photos/IMG_0872.JPG) sichtbar.
Die Signalpfade sind nicht allein anhand der Kabelfarben bestaetigt.

## Besonderheit der Breadboard-Schiene

Im bisherigen Chat wurde eine mit **Plus markierte Versorgungsschiene als
gemeinsame GND-Schiene** beschrieben. Die aufgedruckte Markierung legt das
elektrische Potential nicht fest. Diese Schiene gehoert in diesem Aufbau
zu GND und darf nicht gleichzeitig mit 3,3 V oder 5 V verbunden werden.
Der Nutzer hat am 08.12.2026 nach der Aufforderung zur Leitungsverfolgung
bestaetigt, dass die Board-GND-Leitung auf der rot mit Plus markierten
Schiene endet. Damit ist diese Verbindung als Nutzerbestaetigung dokumentiert;
eine elektrische Durchgangsmessung wurde nicht berichtet.
Die Schiene am Aufbau eindeutig als GND kennzeichnen.

R1 bis R3: jeweils 220 Ohm laut Nutzerbestaetigung vom 08.12.2026.
Dies bestaetigt die Bauteilauswahl, nicht den gemessenen Istwert.

## Noch am Aufbau zu bestaetigen

- Hersteller und genaue Modul-Teilenummer; passendes Board-Pinout.
  Fotografisch lesbar: Board V1.1, Modulschirm ESP-32.
- LED-Polaritaet und vollstaendige gemeinsame Masse elektrisch pruefen.
  Die vier Signalverbindungen sind durch Leitungsverfolgung vom Nutzer
  bestaetigt; je ein Widerstand pro LED ist sichtbar.
- Widerstandstoleranz und Belastbarkeit; bisher keine Widerstandsmessung.
- Versorgungspfad und gemeinsame Masse, einschliesslich eventueller
  Unterbrechungen der Breadboard-Schienen.

Quellen, Nachweisstatus und Bauteilauswahl: [Hardware-Uebersicht](README.md).
