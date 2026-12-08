# Traffic Light Controller

Version **[v1.0.0](https://github.com/FurGamer21/01-Traffic-Light-Controller/releases/tag/v1.0.0)** - Portfolio-Quellrelease vom 8. Dezember 2026.
[Release-Notizen und Pruefumfang](docs/release-v1.0.0.md).

Tastergesteuerte Ampel auf einem **NodeMCU ESP-32S V1.1**, programmiert in C
mit ESP-IDF und FreeRTOS. Das Projekt demonstriert GPIO-Ansteuerung,
eine endliche Zustandsmaschine, nicht blockierende Zeitsteuerung,
Tasterentprellung und automatisierte Host-Tests.

Die Ampel startet mit Gruen. Ein entprellter Tastendruck startet:

**Gelb (1 s) -> Rot (5 s) -> Rot-Gelb (1 s) -> Gruen.**

Waehrend des Zyklus erkannte Tastendruecke werden verworfen. Ein gehaltener
Taster startet keinen zweiten Zyklus. Zeitwechsel erfolgen beim ersten
Update nach Ablauf der jeweiligen Frist; die Schleifenpause betraegt 20 ms,
ist aber keine garantierte maximale Reaktionszeit.

![Aktueller Breadboard-Aufbau](hardware/photos/IMG_0872.JPG)

## Hardware

| Signal | GPIO | Beschaltung |
| --- | --- | --- |
| Rote LED | 23 | Eigener 220-Ohm-Serienwiderstand; LED-Kathode an GND |
| Gelbe LED | 22 | Eigener 220-Ohm-Serienwiderstand; LED-Kathode an GND |
| Gruene LED | 21 | Eigener 220-Ohm-Serienwiderstand; LED-Kathode an GND |
| Taster | 18 | Schliesser gegen GND, interner Pull-up |

Im bestaetigten Aufbau wird eine rot mit Plus markierte Breadboard-Schiene
als GND verwendet. Sie ist elektrisch GND und darf nicht gleichzeitig an
eine positive Versorgung angeschlossen werden.

[Pinbelegung](hardware/pinout.md), [Stueckliste](hardware/bom.csv),
[Fotos und Nachweisstatus](hardware/photos/README.md),
[KiCad-Schaltplan und PDF](hardware/schematics/README.md).

## Projektstruktur

```text
firmware/
  main/                 Anwendung, Ampel-FSM und Tastermodul
  components/           Reserviert fuer spaetere eigene ESP-IDF-Komponenten
  test/                 Separate Unity-Test-App fuer den ESP32 (bisher ohne Faelle)
    host/               PC-Tests der beiden Originalmodule mit GPIO-/Zeit-Stubs
docs/                   Anforderungen, Architektur, Schnittstellen, Anleitungen
hardware/               Stueckliste, Pinout, Fotos, Datenblattlinks und Schaltplan
```

## Firmware bauen und flashen

Voraussetzung ist eine aktivierte ESP-IDF-Umgebung; lokal ist Version 6.1.1
installiert. In VS Code den Ordner `firmware` oeffnen und ueber
`ESP-IDF: Open ESP-IDF Terminal` eine zur Einrichtung passende Shell starten.
In diesem Terminal:

```powershell
idf.py --version
idf.py build
idf.py -p COM4 flash monitor
```

Die Befehle setzen `firmware` als Arbeitsverzeichnis voraus. COM4 ist der
lokal konfigurierte Port und muss auf einem anderen Rechner angepasst werden.
Bei einer frischen Einrichtung vor dem Build zunaechst `idf.py set-target esp32`
und `idf.py menuconfig` ausfuehren. Ein bestehendes Projekt muss nicht vor
jedem Build erneut mit `set-target` konfiguriert werden.

Ausfuehrliche Voraussetzungen, Konfiguration und Pruefschritte:
[Build-, Flash- und Testanleitung](docs/build-and-test.md).

## Automatisierte Host-Tests ohne ESP32

CMake >= 3.22, Ninja und einen nativen C-Compiler benoetigen. Sind `cmake`,
`ctest`, `ninja` und `clang` im PATH, im Repository-Hauptverzeichnis ausfuehren:

```powershell
cmake -S firmware/test/host -B firmware/test/host/build -G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Debug
cmake --build firmware/test/host/build
ctest --test-dir firmware/test/host/build --output-on-failure
```

Die Tests kompilieren `button.c` und `traffic_light.c` unveraendert. GPIO und
Tickquelle werden simuliert. 13 Testfaelle laufen jeweils bei 100 Hz und
1000 Hz. In Debug und Release bestanden alle vier CTest-Programme,
insgesamt 52 Testfallausfuehrungen am 8. Dezember 2026. Ergebnisse und offene Nachweise stehen im
[Testplan](docs/test-plan.md). Host-Tests ersetzen weder einen aktuellen
ESP-IDF-Build noch elektrische Messungen am Board.

## Dokumentation und Stand

- [Anforderungen und Abnahmekriterien](docs/requirements.md)
- [Architektur und Zustandsdiagramm](docs/architecture.md)
- [Modulschnittstellen](docs/interfaces.md)
- [Build, Flash und Tests](docs/build-and-test.md)
- [Entwicklungsumgebung](docs/environment.md)
- [Technische Entscheidungen](docs/decisions.md)
- [Codequalitaet und Pruefbericht](docs/code-quality.md)
- [Aktueller Validierungsbericht](docs/validation-report.md)
- [Portfolio- und Bewerbungsnotizen](docs/portfolio.md)
- [Changelog](docs/CHANGELOG.md)

Die Firmware ist modularisiert. Host-Tests, Hardwaredokumentation und ein
gepruefter KiCad-Anschlussplan liegen vor. Schritt 17 ist fuer den
dokumentierten Funktionsumfang abgeschlossen: 52 Host-Testfallausfuehrungen,
frischer 4-MB-Firmwarebuild, verifiziertes Flashen und sechs vom Nutzer
bestaetigte Hardware-Funktionspruefungen. Dieser Quellstand ist als
Portfolio-Version v1.0.0 im [oeffentlichen GitHub-Repository](https://github.com/FurGamer21/01-Traffic-Light-Controller) veroeffentlicht.

Unbekannte Bauteilspezifikationen, geplante Zusatztests und offene Messungen
sind in Hardware-Uebersicht und Testplan ausgewiesen. Weiterentwicklungen
bewusst committen und neue gepruefte Staende taggen; Builddateien
und lokale Editor-Einstellungen bleiben ausserhalb der Versionsverwaltung.

Der aktuelle 4-MB-Validierungsbuild, die elektronisch erkannten Chipdaten
und die bestaetigten Hardwarebeobachtungen stehen im
[Validierungsbericht](docs/validation-report.md). Exakte reale Zeitmessungen
und elektrische Messwerte sind weiterhin nicht Bestandteil dieses Nachweises.
