# Datenblaetter und Herstellerunterlagen

Gepruefte Links, Stand 8. Dezember 2026. Die Unterlagen sind verlinkt;
lokale PDF-Kopien sind noch nicht hinterlegt.

| Unterlage | Hersteller / Version | Verwendung und Grenze |
| --- | --- | --- |
| [ESP32 Series Datasheet](https://documentation.espressif.com/esp32_datasheet_en.pdf) | Espressif Systems, Version 5.3 | Referenz fuer den klassischen ESP32-SoC. Kein Board-Schaltplan und kein Nachweis fuer die konkrete NodeMCU-Boardrevision. |
| [ESP32 Board](https://docs.sunfounder.com/projects/esp32-starter-kit/en/latest/components/component_esp32_extension.html) | SunFounder, laufende Online-Dokumentation (`latest`) | Allgemeine Kit-Boardbeschreibung und Pinout. Vor Uebernahme mit dem realen NodeMCU ESP32S abgleichen. |
| [LED](https://docs.sunfounder.com/projects/esp32-starter-kit/en/latest/components/component_led.html) | SunFounder, `latest` | Erklaert LED-Polaritaet und Strombegrenzung. Kein eindeutig zugeordnetes Datenblatt der verbauten roten, gelben oder gruenen LED. |
| [Resistor](https://docs.sunfounder.com/projects/esp32-starter-kit/en/latest/components/component_resistor.html) | SunFounder, `latest` | Erklaert Widerstandskennzeichnung. Je 220 Ohm fuer R1 bis R3 vom Nutzer bestaetigt (08.12.2026); Toleranz/Belastbarkeit offen, keine Messung. |
| [Button](https://docs.sunfounder.com/projects/esp32-starter-kit/en/latest/components/component_button.html) | SunFounder, `latest` | Erklaert die Kontakte des gezeigten Kit-Tasters. Die reale Kontaktbelegung vor Uebernahme bestaetigen. |

## Noch benoetigte Zuordnung

Fuer Board/Modul, LEDs, Taster und Widerstaende Hersteller und Teilenummer
erfassen, soweit sie aus dem Kit oder von den Teilen bestimmbar sind.
Danach passende Datenblaetter mit Revision und Abrufdatum zuordnen.
Ist eine Teilenummer nicht ermittelbar, dies dokumentieren und gemessene
Werte als Messung mit Bedingungen kennzeichnen.

Die allgemeinen Kit-Beschreibungen sind keine bauteilspezifischen Datenblaetter.
