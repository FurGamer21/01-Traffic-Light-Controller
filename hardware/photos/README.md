# Aufbau-Fotos

Drei vom Nutzer bereitgestellte Originalfotos wurden unveraendert kopiert.
Dokumentiert und erhalten am 8. Dezember 2026. Aufnahmedatum und geflashter
Firmware-Commit sind nicht unabhaengig bestimmt. Firmware-Basis des zuletzt
geprueften Quellcodes: 3096467; das identifiziert nicht die laufende Firmware.

| Datei | Sichtbarer Inhalt | Grenzen |
| --- | --- | --- |
| [IMG_0872.JPG](IMG_0872.JPG) | Gesamtaufbau mit Breadboard, drei LEDs, drei axialen Widerstaenden, Taster, sechs Steckleitungen (rot, gelb, tuerkis, braun/oliv, schwarz, blau), Board und USB-Kabel. Gruene LED leuchtet im Foto. | Teilweise verdeckte/unscharfe Steckstellen; kein Nachweis fuer den ganzen Ampelzyklus oder reale Zeitvorgaben. |
| [IMG_0873.JPG](IMG_0873.JPG) | Board-Vorderseite mit Schirmaufdruck ESP-32, Antennenstruktur, USB-Anschluss, zwei Onboard-Tastern und leuchtender roter Onboard-LED. | Hersteller und genaue Modul-Teilenummer nicht eindeutig ablesbar; USB-Chip wird nicht allein anhand dieses Bildes zugeordnet. |
| [IMG_0874.JPG](IMG_0874.JPG) | Board-Rueckseite: NodeMCU, ESP-32S, V1.1; Pinbeschriftungen unter anderem P21/P22/P23, GND und P18. | Hand und Steckverbinder verdecken Teile; keine vollstaendige Zuordnung aller Kabel zu GPIOs. |

## Befund und Abgleich

- Boardbezeichnung NodeMCU ESP-32S und Revision V1.1 sind fotografisch belegt.
- Komponentenanzahl stimmt mit der dokumentierten Ampelstruktur ueberein.
- Drei Widerstaende sind sichtbar. Der bisher dokumentierte Wert 220 Ohm
  wird durch diese Fotos nicht fuer alle drei Teile zweifelsfrei bestaetigt;
  Belastbarkeit und exakte Teilenummer sind nicht erkennbar.
  Ergaenzend hat der Nutzer am 08.12.2026 alle drei Widerstaende mit
  jeweils 220 Ohm laut Bauteilauswahl bestaetigt (keine Messung).
- Die sechs Steckleitungen und ein USB-Kabel sind als Fotozaehlung in der
  Stueckliste erfasst; Leitungslaengen und der elektrische Versorgungspfad
  sind daraus nicht bestimmt.
- Die im alten Chat genannte Plus-Schiene als GND ist aus den Fotos nicht
  eindeutig elektrisch nachgewiesen. Kabelfarbe und Schienenmarkierung
  allein legen kein Potential fest. Ergaenzend hat der Nutzer am 08.12.2026
  bestaetigt, dass die Board-GND-Leitung auf der rot mit Plus markierten
  Schiene endet. Dies ist eine Nutzerbestaetigung, kein Fotobeweis oder Messwert.

Ergaenzende Nutzerbestaetigung vom 08.12.2026 nach Leitungsverfolgung:
Rot ueber 220 Ohm an GPIO 23, Gelb ueber 220 Ohm an GPIO 22, Gruen
ueber 220 Ohm an GPIO 21 und Taster zwischen GPIO 18 und GND.
Diese Signalzuordnung stammt aus der Nutzerpruefung, nicht allein aus
der Fotoauswertung. Eine Durchgangsmessung wurde nicht berichtet.

## Verbleibende Nachweise

Widerstandstoleranz und Belastbarkeit sind weiterhin offen; die drei
Nennwerte von jeweils 220 Ohm sind vom Nutzer bestaetigt.
Bei der Leitungspruefung die Board-GND-Verbindung bis zur
gemeinsamen LED-/Tastermasse verfolgen und diese Schiene kennzeichnen.
Falls weitere Fotos erforderlich werden: Tasterkontakte und Widerstaende
gerade von oben ohne verdeckende Kabel aufnehmen. Fuer Umstecken oder
Durchgangs-/Widerstandsmessung die Versorgung abziehen.

Der Fotobefund ergaenzt [pinout.md](../pinout.md) und die
[Hardware-Uebersicht](../README.md); er ist kein bestandener Hardwaretest.
