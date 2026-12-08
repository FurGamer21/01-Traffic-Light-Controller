# Release v1.0.0

Datum: 8. Dezember 2026. Annotierter Git-Tag `v1.0.0`.
Erster Quellrelease des Traffic Light Controllers als Embedded-Portfolio-
Lernprojekt. [GitHub-Repository](https://github.com/FurGamer21/01-Traffic-Light-Controller) und
[Release v1.0.0](https://github.com/FurGamer21/01-Traffic-Light-Controller/releases/tag/v1.0.0).
Der Tag verweist unveraendert auf Commit `23c8dde`; das Quellpaket wurde
direkt daraus erstellt. Nachfolgende Veroeffentlichungs- und Portfolio-
Dokumentation auf main aendert den validierten Programmcode nicht.

## Umfang

- Firmware fuer NodeMCU ESP-32S V1.1 / ESP32-D0WD-V3, Revision 3.1.
- Drei LED-Zweige mit je 220 Ohm, Taster gegen GND und interner Pull-up.
- Ampel-FSM mit 1 / 5 / 1 s Phasen, Entprellung und einmaligem Druckereignis.
- 13 automatisierte Host-Testfaelle sowie Software- und Hardwaredokumentation.
- KiCad-Projekt mit projektlokaler Symbolbibliothek, PDF und Pruefnachweisen.

## Validierung

52 Host-Testfallausfuehrungen in Debug/Release bei 100/1000 Hz bestanden.
Statische Produktionscodeanalyse ohne Befund, frischer ESP-IDF-v6.1.1-Build
mit Xtensa GCC 15.2.0 fuer 4 MB Flash und 100 Hz erfolgreich. Das Image
wurde auf COM4 geflasht und durch esptool verifiziert. Alle sechs
Hardware-Funktionspruefungen wurden vom Nutzer Furkan bestaetigt.

Der Build fand vor dem abschliessenden Commit statt und traegt deshalb
den historischen eingebetteten Bezeichner `3096467-dirty`. Quellcode und
Konfiguration sind durch die Pruefsummen dem Release zugeordnet. Die
geprueften Produktionsdateien wurden bei der Release-Vorbereitung nicht
inhaltlich geaendert. Ein neuer Build vom Tag kann wegen Versionsmetadaten
eine andere Binaerpruefsumme haben. Das Quellpaket enthaelt keine Firmware-
Binaerdateien; die Hashes des tatsaechlich getesteten Images stehen im
[Validierungsbericht](validation-report.md).

## Bekannte Grenzen

Hardwaretests sind qualitative Nutzerbeobachtungen, keine exakten
Timing-/Strommessungen. Reale Timing-Toleranzen, maximale Loop-Verzoegerung,
vollstaendige Bauteilspezifikationen und ein definierter sicherer Zustand
bei Hardwarefehlern sind nicht nachgewiesen. Host-Fehlertests pruefen den
Aufruf von ESP_ERROR_CHECK, nicht den echten ESP32-Panic-/Neustartpfad.
Der Schaltplan zeigt verwendete logische Boardanschluesse; Footprints und
PCB sind nicht Teil dieses Releases. Siehe Hardware-Uebersicht und Testplan.

## Lokales Quellpaket

Nach dem Tag wird `build/releases/v1.0.0-source.zip` mit `git archive`
direkt aus dem Tag erzeugt; daneben liegt eine SHA-256-Datei. Der Ordner
ist absichtlich durch die Build-Regel ignoriert. Das Paket enthaelt genau
die versionierten Dateien, keine lokalen SDKCONFIG-/Build-/Editor-Dateien.
Die vorbestehende lokale `firmware/.clangd` ist nur im Git-Checkout lokal
ausgeschlossen und nicht Teil des Releases.

Zum Wiederherstellen den Tag auschecken oder das Quellpaket entpacken.
Anleitungen: [Build und Tests](build-and-test.md), [Testplan](test-plan.md),
[Hardware-Uebersicht](../hardware/README.md).

## Kanonische Quellpruefsummen

Die lokalen Dateien im Validierungsbericht koennen CRLF-Zeilenenden haben.
Git versioniert die folgenden Textdateien mit LF; die Pruefung vor dem
Commit stellt sicher, dass ausschliesslich CRLF zu LF normalisiert wird.
Diese SHA-256-Werte identifizieren die entsprechenden Git-Blobs und
Dateien im Quellpaket:

| Datei | SHA-256 mit LF-Zeilenenden |
| --- | --- |
| `firmware/main/main.c` | `61e20de2bcc2f8cea7113ca66a3025a675c47224d2c067bd93928f01363ccb69` |
| `firmware/main/button.c` | `3a84a026880ca1199b5da1538c6fbdf8fab33a2bc983932ab45aee462dc0478f` |
| `firmware/main/traffic_light.c` | `c084dd3c0ba2e874644245d49e3801043c4d3b929ff7879aff0f5c4496c0c30e` |
| `firmware/sdkconfig.defaults` | `6acfced76a0d9f3cdf75251f7248f12d1b958891c873c7e8ac29bce1564ecec6` |
| `firmware/test/host/test_main.c` | `49a6db67a7147b9b6b8cf13b81f99bde7506b107cbdf8c7a65630c06666f03ef` |
| `firmware/test/host/test_support.c` | `7efd8ce89f4015e2cdd615ff12517f53bc153564955e50eb9629d28670eefe37` |
| `firmware/test/host/test_support.h` | `98deca16a8705f7f6b14669c2e8760b47698c2e313ca5ca339c66d8be7836f7c` |
| `firmware/test/host/stubs/esp_err.h` | `ff62b7c36edb02fd1587303fc8dbd226bc859f71b28e0531e6c32fb7cbea5f7b` |
| `firmware/test/host/CMakeLists.txt` | `350ed220c84843476498bb78414d2299a35d98a0d849806bdcf62499d0f708b7` |
| `firmware/test/host/stubs/driver/gpio.h` | `96c9b3341a3bad83a2e57441ddc12d0183158fcb21d9575b2df03bcf5ac3c0d3` |
| `firmware/test/host/stubs/freertos/FreeRTOS.h` | `c41fb08278fa792e93918e490a71baf8210b604e4fba1a704741d47a5c40f052` |
| `firmware/test/host/stubs/freertos/task.h` | `cc4b6c4dd328d898bc8e0fe9192dab9e4149ab4fd1da5853ae9371389e5f443a` |
