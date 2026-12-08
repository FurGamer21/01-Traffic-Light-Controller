# Entwicklungsumgebung

Stand: 8. Dezember 2026. Lokale Pfade und COM-Port sind rechnerabhaengig.

## Hardware und Firmware

| Merkmal | Dokumentierter Stand | Quelle / Grenze |
| --- | --- | --- |
| Board | NodeMCU ESP-32S | Nutzerangabe und Fotos |
| Boardrevision | V1.1 | Rueckseitenaufdruck IMG_0874.JPG |
| Modulschirm | ESP-32 | IMG_0873.JPG; genaue Modul-Teilenummer und Hersteller offen |
| Betriebssystem | Windows | Lokale Entwicklungsumgebung |
| ESP-IDF | v6.1.1, installiert unter `C:\esp\v6.1.1\esp-idf` | Ausgabe von `idf.py --version`; isolierter Aufruf ohne aktivierte Umgebung endete zugleich mit Umgebungsfehler |
| Python der eingerichteten IDF-Installation | `C:\Espressif\tools\python\v6.1.1\venv\Scripts\python.exe` | Vorhandener lokaler Interpreter; Build erfordert passende Aktivierung |
| Target | esp32, Xtensa | Lokales `firmware/sdkconfig` und `firmware/build/project_description.json` |
| FreeRTOS-Tickrate | 100 Hz | Lokales `CONFIG_FREERTOS_HZ=100`, ein Tick = 10 ms |
| Chip (elektronisch ausgelesen) | ESP32-D0WD-V3, Revision v3.1, Quarz 40 MHz | esptool 5.7.0 ueber COM4, 08.12.2026 |
| Flashgroesse (erkannt) | 4 MB | esptool flash-id; JEDEC-Herstellerkennung 20, Device 4016 |
| Flashgroesse (Validierungsbuild) | 4 MB | Neue Konfiguration unter firmware/build/validation/sdkconfig und versionierte 4-MB-Vorgabe; alte lokale Konfigurationen koennen weiter 2 MB enthalten |
| Serieller Port | COM4, UART | Lokale VS-Code-Einstellung unter `firmware/.vscode/settings.json`; Port kann wechseln |
| Monitorbaudrate | 115200 | Lokales `CONFIG_ESPTOOLPY_MONITOR_BAUD` |
| Basis des Validierungslaufs | `3096467` plus damalige Arbeitsaenderungen | Historischer Buildbezeichner 3096467-dirty; Quellstand jetzt v1.0.0 zugeordnet |

Fotos: [Aufbau-Fotos](../hardware/photos/README.md).

Der vorhandene Firmware-Buildordner verweist auf `9ccfe8b-dirty`. Er wird
nicht als Nachweis eines aktuellen Builds gewertet. Build/Flash und
Hardwarefunktion wurden im bisherigen Projektverlauf berichtet, aber in
diesem Dokumentationsschritt nicht erneut ausgefuehrt.

## Host-Tests und Schaltplan

| Werkzeug | Lokal verwendete Version / Ort |
| --- | --- |
| Nativer C-Compiler | LLVM-MinGW UCRT, Clang 23.1.6; per winget installiert |
| CMake | 4.0.3, `C:\Espressif\tools\cmake\4.0.3\bin` |
| Ninja | 1.12.1, `C:\Espressif\tools\ninja\1.12.1` |
| Host-Build | Debug und Release, C11, 100 Hz und 1000 Hz, unsigned 32-Bit-Ticks |
| KiCad | 10.0.8, `C:\Users\Furkan\AppData\Local\Programs\KiCad\10.0\bin` |

Die Windows-Anwendungssteuerung hatte den nativen Compiler zunaechst
blockiert (4551). Nach der vom Nutzer vorgenommenen Deaktivierung von
Smart App Control konnten die Host-Tests erfolgreich gebaut und ausgefuehrt
werden. Daraus wird keine allgemeine Installationsvoraussetzung abgeleitet.

## Reproduzierbarkeit

`sdkconfig`, Buildordner und VS-Code-Einstellungen sind lokal und nicht
versioniert. `sdkconfig.defaults` fixiert seit Schritt 16 die Tickrate
auf 100 Hz und seit Schritt 17 die erkannte 4-MB-Flashgroesse fuer neue Konfigurationen. Weitere hardwareabhaengige Einstellungen
muessen mit dem konkreten Board abgeglichen werden. Aktivierung, Konfigurationsabgleich und Befehle:
[Build-, Flash- und Testanleitung](build-and-test.md).

## Qualitaetspruefung nach Schritt 15

`sdkconfig.defaults` enthaelt seit Schritt 16 die dokumentierte Tickrate
`CONFIG_FREERTOS_HZ=100`. Der isolierte IDF-Aufruf wurde fuer den Qualitaetsbuild
mit den zur vorhandenen Einrichtung passenden Prozessvariablen aktiviert;
System-PATH und globale Einstellungen wurden nicht geaendert.
Der aktuelle Pruefstand ist in [code-quality.md](code-quality.md) festgehalten.

## Finale Softwarevalidierung

Der neuere [Validierungsbericht](validation-report.md) beschreibt die
13 Testfaelle (52 Ausfuehrungen), den frischen 4-MB-Build und den Flashstatus.
MAC-Adresse und weitere geraetespezifische Kennungen werden fuer das
Portfolio nicht benoetigt und wurden hier nicht uebernommen.
