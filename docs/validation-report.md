# Validierungsbericht - Schritt 17

Stand: 8. Dezember 2026. **Software-Nachweise bestanden; funktionale Hardware-Abnahme laut Nutzer bestanden.**
Der Prueflauf fand vor dem abschliessenden Commit auf Basis von `3096467`
mit damals uncommitteten Qualitaetsaenderungen, erweiterten Host-Tests und
4-MB-Vorgabe statt. Dieser validierte Quellstand ist dem lokalen Tag
`v1.0.0` zugeordnet; siehe [Release-Notizen](release-v1.0.0.md).

## Umgebung und Geraeteerkennung

| Merkmal | Ergebnis / Quelle |
| --- | --- |
| Board | NodeMCU ESP-32S V1.1, Fotos und Nutzerbestaetigung |
| Chip | ESP32-D0WD-V3, Revision v3.1, esptool 5.7.0 ueber COM4 |
| Flash | 4 MB erkannt; JEDEC-Herstellerkennung 20, Device 4016 |
| Quarz | 40 MHz laut esptool |
| Firmwarewerkzeuge | ESP-IDF v6.1.1, Xtensa GCC 15.2.0 |
| Host-Werkzeuge | Clang 23.1.6, CMake 4.0.3, Ninja 1.12.1 |

Chip-/Flashauslesen setzte den ESP32 zurueck, schrieb aber keine Firmware.
Boardhersteller und exakte Modul-Teilenummer sind daraus nicht bestimmt.

## Software-Nachweise

| Pruefung | Ergebnis |
| --- | --- |
| Host Debug, 100 / 1000 Hz | 2/2 CTest-Programme, jeweils 13 Faelle bestanden |
| Host Release, 100 / 1000 Hz | 2/2 CTest-Programme, jeweils 13 Faelle bestanden |
| Gesamt | 52 erfolgreiche Testfallausfuehrungen, 0 fehlgeschlagene Faelle |
| Zusatzziele P-01 bis P-04 | Erledigt im dokumentierten Umfang; siehe [Testplan](test-plan.md) |
| Statische Produktionscodeanalyse | Ergebnis aus Schritt 16 ohne Befund uebernommen; die drei Produktionsmodule sind seitdem unveraendert |
| KiCad-Anschlussplan | Bereits gepruefte Netzliste und ERC mit 0 Fehlern/0 Warnungen uebernommen; Schaltung seitdem unveraendert |

Die fuenf neuen Faelle pruefen kurze Druecke in allen beschaeftigten Phasen,
verspaetete Updates, Start mit gehaltenem Taster sowie simulierte GPIO-
Konfigurations-/Ausgabefehler. Der Nutzer hat das Startverhalten festgelegt:
einmaliger Zyklus nach der Entprellung, auch bei bereits gedruecktem Taster.
Der Host-Fehlerhandler prueft die Aufrufe von ESP_ERROR_CHECK und das Stoppen
weiterer Ausgaben, nicht einen realen ESP32-Panic-/Neustart.

## Firmware-Build und Flash

Frischer Build unter `firmware/build/validation` mit eigener SDKCONFIG-Datei.
100 Hz und 4 MB sind aus `sdkconfig.defaults` in diese neue Konfiguration
uebernommen. Alte lokale SDKCONFIG-Dateien wurden nicht ersetzt.
Build erfolgreich, Projektversion `3096467-dirty`.
Anwendungsimage: 149824 Bytes.
SDK-eigene Kconfig-Hinweise verhinderten den erfolgreichen Build nicht.

**Flashstatus:** Erfolgreich ueber COM4 geschrieben; esptool bestaetigte die Datenhashes und setzte das Board danach zurueck.

Der alte 2-MB-Qualitaetsbuild bleibt als historischer Pruefstand erhalten;
fuer diese Abnahme wird das neue Validierungsimage verwendet.

## Manuelle Hardwarepruefung - funktional bestanden

Alle sechs Pruefungen wurden am frisch geflashten Board durch den Nutzer
Furkan beobachtet und im Chat bestaetigt. Die letzten beiden Pruefungen
wurden nach ausdruecklicher Rueckfrage gemeinsam mit Ja bestaetigt.
Fruehere Testergebnisse wurden nicht als Ersatz uebernommen.

| ID | Ablauf und erwartete Beobachtung | Ergebnis |
| --- | --- | --- |
| HW-01 | Nach Reset ohne gedrueckten Taster leuchtet nur Gruen und bleibt ohne Eingabe an. | Bestanden laut Nutzerbeobachtung am 08.12.2026: nach Flash/Reset nur Gruen. |
| HW-02 | Ein Druck: Gelb, Rot, Rot-Gelb, Gruen. Qualitativ etwa 1 / 5 / 1 s; quantitative Messwerte separat erfassen. | Bestanden laut Nutzerbeobachtung am 08.12.2026: vollstaendige Abfolge mit ungefaehr 1 / 5 / 1 s; keine quantitative Messung. |
| HW-03 | Taster einen kompletten Zyklus und danach weiter halten: kein zweiter Zyklus. | Bestanden laut Nutzerbeobachtung am 08.12.2026: mindestens 10 s gehalten, nur ein Zyklus und danach Gruen. |
| HW-04 | Nach entprelltem Loslassen erneut druecken: neuer vollstaendiger Zyklus. | Bestanden laut Nutzerbeobachtung am 08.12.2026: nach Loslassen und erneutem Druck startet wieder ein Zyklus. |
| HW-05 | Je ein kurzer Druck waehrend Gelb, Rot und Rot-Gelb; vor Gruen loslassen: keine Verlaengerung und kein nachtraeglicher Zyklus. | Bestanden laut Nutzerbestaetigung am 08.12.2026: Abfolge in allen drei Phasen unveraendert, kein zusaetzlicher Zyklus. |
| HW-06 | Externen Taster halten und EN/Reset betaetigen: nach Entprellung ein Zyklus, danach bei weiterem Halten kein zweiter. | Bestanden laut Nutzerbestaetigung am 08.12.2026: genau ein Zyklus und danach dauerhaft Gruen trotz Halten. |

Datum: 08.12.2026. Beobachter: Furkan. Ergebnisse: Nutzerangaben,
keine unabhaengige optische oder messtechnische Erfassung durch Codex.
Eine visuelle Bestaetigung der Abfolge ist keine Messung der exakten Zeiten.
Reale Timing-Toleranzen und maximale Loop-Verzoegerung sind noch nicht
quantitativ festgelegt. Elektrische Messungen, LED-Daten, Widerstandstoleranz
und Belastbarkeit bleiben als bekannte Grenzen in der Hardwaredokumentation.
Ein definierter sicherer Fehlerzustand wird nicht zugesichert.

## Abschluss und verbleibender Umfang

Schritt 17 ist fuer die dokumentierte Software- und funktionale
Hardwarevalidierung abgeschlossen: 52 Host-Testfallausfuehrungen bestanden,
frischer 4-MB-Build erfolgreich, Flashdaten verifiziert und sechs manuelle
Funktionspruefungen vom Nutzer bestaetigt. Quantitative Timing- und
elektrische Nachweise bleiben die oben genannten Grenzen. Es wird keine
vollstaendige elektrische oder sicherheitstechnische Freigabe behauptet.
Der abschliessende Quellstand wird in Schritt 18 durch Commit und den
annotierten lokalen Tag `v1.0.0` gesichert. Eine Veroeffentlichung ist nicht
Teil dieses Prueflaufs. Details und Grenzen des Quellreleases stehen in
den [Release-Notizen](release-v1.0.0.md).

## Fingerabdruecke des Validierungsstands

SHA-256 der tatsaechlich geprueften lokalen Dateien und des geflashten
Images. Git kann Text-Zeilenenden normalisieren; die entsprechenden
kanonischen LF-Pruefsummen fuer den Quellrelease stehen in den Release-Notizen:

| Datei | SHA-256 |
| --- | --- |
| `firmware/main/main.c` | `488934fa54326d2fe33ae9a9bb1e1c24da94b5b9d13e1a43a4103fdafdec224e` |
| `firmware/main/button.c` | `c9919aac03af6bd8b24e97c4487082670bdb9a17dfdec0ccedbd5a89d1b1b500` |
| `firmware/main/traffic_light.c` | `77b10657445005669451711da0700f9e99a3290e1eafd98c4ce07aad789ec2db` |
| `firmware/sdkconfig.defaults` | `6acfced76a0d9f3cdf75251f7248f12d1b958891c873c7e8ac29bce1564ecec6` |
| `firmware/test/host/test_main.c` | `bbcd23419a3ae97070d4f577525edf76f640e18472fd01d7c138c2aa595deb6d` |
| `firmware/test/host/test_support.c` | `524286acaa398349a3f6913129ea04a048824135331cf30ebce12a2ac1ce0d8b` |
| `firmware/test/host/test_support.h` | `3ea2f8c668231cb0c190e7cca84284edc1913e9edb7789a3359c28782d6e9420` |
| `firmware/test/host/stubs/esp_err.h` | `d5a4229432c6ffcbd00e1c90f6920bfaa048d883c7c66359de3d26d4b8f97981` |
| `firmware/build/validation/traffic_light_controller.bin` | `aebffa70fa3f9735255d9a2734b8a47cf03dee061266d1fabbd14c276d3eaf3d` |
| `firmware/test/host/CMakeLists.txt` | `350ed220c84843476498bb78414d2299a35d98a0d849806bdcf62499d0f708b7` |
| `firmware/test/host/stubs/driver/gpio.h` | `96c9b3341a3bad83a2e57441ddc12d0183158fcb21d9575b2df03bcf5ac3c0d3` |
| `firmware/test/host/stubs/freertos/FreeRTOS.h` | `c41fb08278fa792e93918e490a71baf8210b604e4fba1a704741d47a5c40f052` |
| `firmware/test/host/stubs/freertos/task.h` | `cc4b6c4dd328d898bc8e0fe9192dab9e4149ab4fd1da5853ae9371389e5f443a` |
| `firmware/build/validation/bootloader/bootloader.bin` | `98b4c31214a742522f093c5b7d4aeadc712c91dacb3d28b136742d0ebe8cc121` |
| `firmware/build/validation/partition_table/partition-table.bin` | `7f00b6c042a89b15b0cac534f82ed988caf29278ff5700b0c511eb1b5bb7c820` |
