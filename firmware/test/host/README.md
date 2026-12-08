# Host-Tests ohne ESP32

Die Suite kompiliert die aktuellen Produktionsmodule `firmware/main/button.c`
und `traffic_light.c` ohne Testpatches. `stubs/` und `test_support.c` ersetzen
GPIO, ESP-Fehlerbehandlung und FreeRTOS-Tickquelle. Kein Flashen erforderlich.

## Bauen und ausfuehren

CMake >= 3.22, Ninja und nativen Clang/GCC installieren und in den PATH
aufnehmen. Aus dem Repository-Hauptverzeichnis:

```powershell
cmake -S firmware/test/host -B firmware/test/host/build -G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Debug
cmake --build firmware/test/host/build
ctest --test-dir firmware/test/host/build --output-on-failure
cmake -S firmware/test/host -B firmware/test/host/build/release -G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Release
cmake --build firmware/test/host/build/release
ctest --test-dir firmware/test/host/build/release --output-on-failure
```

Mit GCC `-DCMAKE_C_COMPILER=gcc` verwenden; bei Compilerwechsel einen neuen
Buildordner waehlen. Fuer die Namen aller Faelle CTest mit `-V` starten.

## Testumfang und Ergebnis

13 Testfunktionen laufen je bei 100 Hz und 1000 Hz. Am 8. Dezember 2026
bestanden Debug und Release: vier CTest-Programme mit insgesamt 52
erfolgreichen Testfallausfuehrungen. Compiler: Clang 23.1.6, C11 mit
`-Wall -Wextra -Werror -pedantic`.

- Ampelinitialisierung, Zustandsfolge und Fristgrenzen 1 s / 5 s / 1 s.
- Ignorieren weiterer Ereignisse, erneuter Start und Tick-Ueberlauf.
- Tasterentprellung, Prellen, Halten, Loslassen und Modulinitialisierung.
- Zusammenspiel bei gehaltenem Taster und bei kurzen Druecken in allen
  beschaeftigten Phasen (20-ms-Abtastung, kein gespeicherter Folgestart).
- Verspaetete Updates: keine uebersprungenen Phasen und volle naechste Frist.
- Beim Einschalten gehaltener Taster: ein Ereignis nach der Entprellung.
- Simulierte GPIO-Konfigurationsfehler und Fehler bei jeder der drei
  LED-Ausgaben in Initialisierung und Zyklusstart.

Die Testanzahl wird aus der Falltabelle ermittelt. `CHECK` bleibt auch im
Release-Build aktiv und beendet den Lauf bei Fehler mit Datei, Zeile und
Bedingung. Fehlende erwartete Fehlerbehandlung laesst den Test fehlschlagen.

## Simulierte Fehler und Grenzen

Fuer explizit erwartete ESP-Fehler faengt der Host-Fehlerhandler den
`ESP_ERROR_CHECK`-Aufruf mit `setjmp`/`longjmp` ab. So kann der Test pruefen,
dass der Fehlercode behandelt und keine weitere GPIO-Ausgabe dieses Aufrufs
ausgefuehrt wird. Unerwartete ESP-Fehler fuehren weiterhin zu `abort()`.
Das prueft nicht den echten ESP-IDF-Panic-/Neustartpfad.

Die Simulation verwendet unsigned 32-Bit-Ticks und ersetzt die Treiber.
Sie bestaetigt keine elektrische Verschaltung, Echtzeit-Scheduling oder
LED-Stroeme. Die separate ESP32-Unity-Test-App im uebergeordneten Ordner
bleibt ohne eigene Board-Testfaelle.

Zuordnung der Faelle: [Testplan](../../../docs/test-plan.md).
Aktueller Build-/Flash-/Hardwarestand:
[Validierungsbericht](../../../docs/validation-report.md).
