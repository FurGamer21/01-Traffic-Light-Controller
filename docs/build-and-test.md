# Build, Flash und Tests

Stand: 8. Dezember 2026. Alle Befehle sind fuer PowerShell dargestellt.
Der Dokumentationsschritt fuehrte keinen Build/Flash aus. Die anschliessende
Qualitaetspruefung ist separat unter [code-quality.md](code-quality.md)
protokolliert; es wurde weiterhin nicht geflasht.

## Voraussetzungen

- NodeMCU ESP-32S V1.1, bestaetigter Aufbau gemaess [Pinout](../hardware/pinout.md).
- Installierte und aktivierte ESP-IDF-Umgebung; lokal Version 6.1.1.
- USB-Datenkabel und korrekter serieller Port; lokal ist COM4 konfiguriert.
- Fuer Host-Tests: nativer C-Compiler, CMake >= 3.22 und Ninja.
  Der ESP32-Cross-Compiler ersetzt keinen PC-Compiler.

Werkzeugversionen, lokale Pfade und Konfiguration: [environment.md](environment.md).

## 1. ESP-IDF-Terminal starten

In VS Code `firmware` als Ordner oeffnen, die eingerichtete ESP-IDF-Umgebung
auswaehlen und `ESP-IDF: Open ESP-IDF Terminal` verwenden. Alternativ die
zur eigenen ESP-IDF-Installation gehoerende aktivierte Shell nutzen.
Eine gewoehnliche PowerShell ohne diese Aktivierung reicht lokal nicht aus.

Aus dem Repository-Hauptverzeichnis im aktivierten Terminal:

```powershell
Set-Location firmware
idf.py --version
```

Nur fortfahren, wenn die Version ohne Umgebungsfehler ausgegeben wird.
Falls die Shell eine fehlende Python-Umgebung meldet, zuerst die Auswahl
der vorhandenen ESP-IDF-Einrichtung korrigieren. Keine fehlenden Umgebungs-
Dateien durch leere Platzhalter ersetzen. Die lokale isolierte Versions-
Abfrage ausserhalb einer aktivierten Shell war noch nicht fehlerfrei.

## 2. Target und Konfiguration

Bei einer neuen Einrichtung, bevor ein vorhandenes `sdkconfig` angepasst wird:

```powershell
idf.py set-target esp32
idf.py menuconfig
```

`set-target` nicht routinemaessig vor jedem Build ausfuehren, da es die
Konfiguration neu erzeugen kann. Fuer das aktuelle Verhalten 100 Hz als
FreeRTOS-Tickrate verwenden. Auf dem angeschlossenen Board erkannte esptool
in Schritt 17 4 MB Flash. `sdkconfig.defaults` waehlt daher fuer neue
Konfigurationen 4 MB. Aeltere lokale SDKCONFIG-Dateien enthalten noch 2 MB;
fuer den dokumentierten Validierungslauf die neue Konfiguration verwenden.

`sdkconfig` ist absichtlich nicht versioniert. `sdkconfig.defaults` fixiert
seit Schritt 16 `CONFIG_FREERTOS_HZ=100` und seit Schritt 17 die 4-MB-Flashauswahl fuer neu erzeugte Konfigurationen.
Ein vorhandenes `sdkconfig` hat Vorrang; dessen Tickrate deshalb ebenfalls
pruefen. Target und hardwareabhaengige Flash-Einstellungen weiterhin
bewusst abgleichen.

## 3. Firmware bauen

Im Ordner `firmware`:

```powershell
idf.py build
```

Erwartung: erfolgreicher Abschluss ohne Compilerfehler und neue Artefakte
unter `firmware/build`. Fuer einen protokollierten Lauf Datum, SDK-Version,
Target, relevante Konfiguration, Commit und lokale Aenderungen notieren.
Der urspruengliche Buildordner nennt `9ccfe8b-dirty` als Projektversion.
Der getrennte Qualitaetsbuild und dessen Ergebnis sind im
[Qualitaetsbericht](code-quality.md) dokumentiert.

## 4. Flashen und beobachten

Nach erfolgreichem Build den bestaetigten Aufbau anschliessen. Kabel nur
bei abgezogener Versorgung umstecken. Im selben Terminal:

```powershell
idf.py -p COM4 flash monitor
```

COM4 bei Bedarf ersetzen. Der Monitor laesst sich normalerweise mit `Ctrl+]`
beenden. Die aktuelle Anwendung erzeugt keine eigenen Status-Logmeldungen;
die Funktionspruefung erfolgt an den LEDs und am Taster.

Start Gruen, Druck startet Gelb/Rot/Rot-Gelb/Gruen. Halten darf keinen
zweiten Zyklus ausloesen. Die detaillierte Hardware-Abnahme und noch offene
Timing-Toleranzen stehen im [Testplan](test-plan.md). Ein gegluecktes Flashen
allein ist kein bestandener Funktionstest.

## 5. Host-Tests

Im Repository-Hauptverzeichnis, ohne ESP32 und ohne ESP-IDF-Aktivierung.
Mit nativen Werkzeugen im PATH:

```powershell
cmake -S firmware/test/host -B firmware/test/host/build -G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Debug
cmake --build firmware/test/host/build
ctest --test-dir firmware/test/host/build --output-on-failure
```

Mit GCC `-DCMAKE_C_COMPILER=gcc` verwenden. Fuer einen Compilerwechsel
einen neuen Buildordner waehlen, damit CMake keinen alten Compiler-Cache nutzt.
Fuer die Namen aller 13 Faelle je Tickrate `ctest --test-dir firmware/test/host/build -V`
verwenden. Erwartung je Buildvariante: beide CTest-Programme bestanden,
insgesamt 26 Testfallausfuehrungen. Debug und Release zusammen ergeben 52.
Der dokumentierte Lauf verwendete Clang 23.1.6.

Sind CMake/Ninja lokal nicht im PATH, in dieser PowerShell-Sitzung vorab:

```powershell
$env:PATH = 'C:\Espressif\tools\cmake\4.0.3\bin;C:\Espressif\tools\ninja\1.12.1;' + $env:PATH
```

Der native Clang-Compiler muss ebenfalls erreichbar sein. Alternativ beim
ersten CMake-Aufruf `-DCMAKE_C_COMPILER="C:/Pfad/zum/nativen/clang.exe"`
mit dem echten Compilerpfad uebergeben. Das sind Sitzungseinstellungen,
keine notwendige dauerhafte Aenderung des System-PATH.

## 6. Separate ESP32-Unity-Test-App

`firmware/test` ist eine separate ESP-IDF-App mit Unity-Menue. Sie enthaelt
bisher keine konkreten Board-Testfaelle und ist nicht der Host-Testordner.
Ihr Build/Flash wird nicht durch die obigen Host-Befehle ausgefuehrt.
Flashen dieser App ersetzt die normale Anwendung auf dem ESP32.
Anleitung: [firmware/test/README.md](../firmware/test/README.md).

## 7. Schaltplan pruefen

Das KiCad-Projekt unter `hardware/schematics` oeffnen. PDF-Export,
Netzlistenexport und ERC sind in dessen [README](../hardware/schematics/README.md)
dokumentiert. Der vorhandene Anschlussplan bestand den ERC mit 0 Fehlern
und 0 Warnungen; das ersetzt keine elektrische Messung.

## Release-Konfiguration der Host-Tests

Der Release-Lauf aus Schritt 16 verwendet einen getrennten, ebenfalls
ignorierten Ordner. Damit bleibt der vorhandene Debug-Build erhalten:

```powershell
cmake -S firmware/test/host -B firmware/test/host/build/release -G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Release
cmake --build firmware/test/host/build/release
ctest --test-dir firmware/test/host/build/release --output-on-failure
```

## Dokumentiertes Validierungsimage

Im passend aktivierten ESP-IDF-Terminal, aus `firmware`:

```powershell
$validationConfig = Join-Path (Get-Location) 'build/validation/sdkconfig'
idf.py -B build/validation -D "SDKCONFIG=$validationConfig" build
idf.py -B build/validation -p COM4 flash
```

Dies verwendet den separaten Build mit 4 MB Flash und 100 Hz. Die normale
lokale Konfiguration wird nicht ersetzt. Nach dem Flashen den manuellen
Pruefablauf im [Validierungsbericht](validation-report.md) durchfuehren.
