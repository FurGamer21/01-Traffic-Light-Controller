# Testplan und Ergebnisse

Stand: 8. Dezember 2026. Anforderungen: [requirements.md](requirements.md).
Die aktuelle Suite umfasst T-01 bis T-13: 13 Testfunktionen mit mehreren
Teilpruefungen. Jede Funktion laeuft bei 100 Hz und 1000 Hz, jeweils in Debug
und Release. Das ergibt vier CTest-Programme und 52 Testfallausfuehrungen.
Die acht urspruenglichen Faelle und ihre Ergebnisse bleiben nachvollziehbar;
der aktuelle Gesamtstand steht im [Validierungsbericht](validation-report.md).
Die IDs sind Dokumentations-IDs; die Zuordnung zum Code erfolgt ueber Funktionsnamen.

## Testverfahren

Vor jedem Fall werden die benoetigten simulierten GPIO-Werte und Module
initialisiert. Zeit wird durch explizite unsigned 32-Bit-Ticks vorgegeben;
die Tests warten nicht auf reale Sekunden. Die Tests kompilieren die
Originalmodule `button.c` und `traffic_light.c`. GPIO-Aufrufe und FreeRTOS-
Zeitfunktionen werden durch Host-Stubs ersetzt.

Eine fehlgeschlagene `CHECK`-Pruefung beendet das Testprogramm mit Fehlercode
und nennt Datei, Zeile und Bedingung. Die folgenden Faelle gelten als
bestanden, wenn alle zugeordneten Pruefungen bei beiden Tickraten bestehen.
Build- und Ausfuehrungsbefehle: [Host-README](../firmware/test/host/README.md).

## Automatisierte Testfaelle und Zuordnung

| ID / Testfunktion | Ablauf und erwartetes Ergebnis | Anforderungen | Ergebnis am 08.12.2026 |
| --- | --- | --- | --- |
| T-01 `traffic_init` | Initialisieren: nur Gruen, konfigurierte LED-Pins als Ausgaenge. Aufruf ohne Ereignis nach 60 s: weiterhin Gruen. | F-01 | Bestanden, beide Tickraten |
| T-02 `traffic_boundaries` | Ereignis in Gruen startet Gelb. Je einen Tick vor und genau an den Grenzen 1 s / 5 s / 1 s pruefen: korrekte LED-Kombinationen und Wechsel. Weitere Ereignisse im Zyklus verschieben die Fristen nicht. Danach ohne Ereignis Gruen, neues Ereignis startet erneut. Erneute Initialisierung stellt Gruen her. | F-02, F-03, F-04 (Teilnachweis), F-07 | Bestanden, beide Tickraten |
| T-03 `traffic_wrap` | Den Zyklus mit drei Startwerten nahe `UINT32_MAX` ausfuehren, sodass der Tick-Ueberlauf jeweils in Gelb, Rot oder Rot-Gelb liegt. Fristen und Ausgaenge bleiben korrekt. | N-02, F-03 | Bestanden, beide Tickraten |
| T-04 `button_boundaries` | Eingang mit Pull-up konfigurieren. Druecken: vor 50 ms kein Ereignis, genau an der Grenze einmalig `true`, bei Halten weiter `false`. Nach stabil entprelltem Loslassen erzeugt ein neuer Druck wieder ein Ereignis. | F-05, F-06 | Bestanden, beide Tickraten |
| T-05 `button_bounce` | Rohsignal bei 0/20/40 ms wechseln. Kein Ereignis vor 90 ms, genau bei 90 ms ein Ereignis. Ein anschliessendes Loslassen fuer nur 20 ms gibt keinen weiteren Druck frei. | F-05, F-06 | Bestanden, beide Tickraten |
| T-06 `button_wrap` | Druck kurz vor dem 32-Bit-Tick-Ueberlauf beginnen. Vor 50 ms kein Ereignis, an der Grenze ein Ereignis, danach bei Halten keines. | N-02, F-05, F-06 | Bestanden, beide Tickraten |
| T-07 `button_reset` | Einen Druck ausloesen, dann bei weiter gedruecktem Rohsignal neu initialisieren. Der folgende Aufruf startet erneut eine Entprellfrist; an deren Grenze entsteht wieder ein Ereignis. | F-07 | Bestanden, beide Tickraten |
| T-08 `integration` | Beide Module verbinden: entprellter Druck startet den vollstaendigen Zyklus. Taster bleibt gehalten und wird in jeder Phase abgefragt. Nach Rueckkehr zu Gruen entsteht auch bei einem spaeteren Aufruf kein neuer Zyklus. | F-02, F-06, F-08 | Bestanden, beide Tickraten |
| T-09 `busy_phase_presses` | Je ein entprellter kurzer Druck in Gelb, Rot und Rot-Gelb, vor Gruen wieder losgelassen. Alle 20-ms-Schritte pruefen; pro Versuch genau zwei Ereignisse, unveraenderter Zyklus, kein gespeicherter Folgestart und neuer Druck danach moeglich. | F-04, F-08 | Bestanden, beide Tickraten, Debug/Release |
| T-10 `late_updates` | Nach Zyklusstart 20 s spaeter updaten: nur Wechsel nach Rot. Gleicher Tick schaltet nicht weiter; volle 5 s Rot ab dem tatsaechlichen Wechsel bleiben erhalten. | Zeitmodell, F-03 | Bestanden, beide Tickraten, Debug/Release |
| T-11 `held_at_start` | Taster vor Initialisierung Low: vor 50 ms Gruen, an der Entprellgrenze Gelb, danach kein wiederholtes Ereignis bei Halten. | F-09 | Bestanden, beide Tickraten, Debug/Release |
| T-12 `initialization_errors` | Fehler in gpio_config fuer Taster und Ampel injizieren. Host-Fehlerhandler muss den Fehler empfangen; bei fehlgeschlagener Ampelkonfiguration erfolgen keine LED-Ausgaben. | N-07 | Bestanden, beide Tickraten, Debug/Release |
| T-13 `output_errors` | Fehler jeweils beim ersten, zweiten und dritten LED-Aufruf in Initialisierung und Zyklusstart injizieren. Fehlerbehandlung tritt ein; weitere GPIO-Ausgaben dieses Aufrufs unterbleiben. | N-07 | Bestanden, beide Tickraten, Debug/Release |

N-03 bis N-05 betreffen ausserdem Build, Runner und die Ausfuehrung aller
Faelle. N-01 ist durch Codepruefung nachvollziehbar: Die Update-Funktionen
enthalten keine Warteaufrufe; `main.c` fragt beide Module ab und ruft danach
`vTaskDelay(pdMS_TO_TICKS(20))` auf. Laufzeit- oder Scheduling-Messungen
lassen sich daraus nicht ableiten.

## Historischer erster Host-Testlauf (vor Schritt 16/17)

| Merkmal | Wert |
| --- | --- |
| Datum | 8. Dezember 2026 |
| Plattform | Windows, nativer x86-64-Host, ohne ESP32 |
| Werkzeuge | LLVM-MinGW / Clang 23.1.6, CMake 4.0.3, Ninja 1.12.1 |
| Build | Debug, C11, `-Wall -Wextra -Werror -pedantic`; erfolgreich |
| Firmwarestand | Basis-Commit `3096467`; `button.c` und `traffic_light.c` unveraendert |
| Teststand | Neue Dateien unter `firmware/test/host`, zum Laufzeitpunkt noch nicht committet |
| Ergebnis | 2/2 CTest-Programme bestanden, 8/8 Faelle je Tickrate, 16 erfolgreiche Testfallausfuehrungen |
| Testdauer | CTest gesamt 0,11 s; kein Nachweis realer Hardwarezeiten |
| Grenzen | Simulierte GPIOs, erfolgreiche Treiberaufrufe, unsigned 32-Bit-Ticks; kein ESP-IDF-Firmware-Build, Flashen oder Hardwaretest in diesem Lauf |

Der initiale Compilerstart wurde durch Windows-Anwendungssteuerung blockiert
(Fehler 4551). Nach der vom Nutzer vorgenommenen Deaktivierung von Smart App
Control konnten Build und Tests ausgefuehrt werden.

## Erledigung der geplanten Software-Nachweise

| Plan-ID | Stand nach Schritt 17 |
| --- | --- |
| P-01 | Erledigt durch T-09: echte kurze Druckereignisse in jeder beschaeftigten Phase. |
| P-02 | Erledigt durch T-10: verspaetete Updates ueberspringen keine Phasen. |
| P-03 | Startverhalten vom Nutzer festgelegt und durch T-11 geprueft. Implementierte GPIO-Fehlerbehandlung durch T-12/T-13 mit Host-Fehlerhandler geprueft; realer ESP32-Panic-/Neustartpfad nicht injiziert. |
| P-04 | Bereits in Schritt 16 erledigt; erweiterte Suite auch in Release bestanden. |

## Hardware-Abnahme und Firmware-Build

Die folgende Tabelle beschreibt die Abnahmeziele. Der aktuelle Stand
nach erneutem Build, Flashen und Nutzerpruefung ist im
[Validierungsbericht](validation-report.md) dokumentiert. Sichtpruefung
und qualitative Funktionstests ersetzen keine elektrischen Messungen:

| ID | Pruefung und erwartetes Ergebnis | Status |
| --- | --- | --- |
| H-01 | Board, Versorgung, Widerstaende und tatsaechliche GPIO-Verbindungen mit Pinout und Datenblaettern abgleichen. Nach Start nur Gruen; jeder Ausgang steuert die richtige LED. | Pinout, Fotos und Nutzer-Leitungsverfolgung vorhanden; offene elektrische Spezifikationen bleiben gekennzeichnet |
| H-02 | Zykluszeiten, Reaktionsverhalten, Entprellung, gehaltenen Taster und Abfragen waehrend des Zyklus am Board pruefen. Reale Timing-Toleranzen vor der Abnahme festlegen. | Funktionsbeobachtungen siehe Validierungsbericht; quantitative Timing-Messungen und Toleranzen offen |
| H-03 | Reproduzierbaren ESP-IDF-Build und Flash mit dokumentiertem Board, SDK, Konfiguration und Commit nachweisen; anschliessend Verhalten am Board pruefen. | Frischer Build und Flash in Schritt 17; Image-Hash und aktuelle Beobachtungen siehe Validierungsbericht |

Jedes Hardwareprotokoll soll Datum, Tester, Board/SoC, SDK-Version, Commit
und lokale Aenderungen, Konfiguration, Messmittel, Ablauf, Soll-/Istwerte
sowie Ergebnis und Abweichungen enthalten. Abschliessende Wiederholung und
Freigabe sind fuer Schritt 17 vorgesehen.

## Erneute Softwarepruefung in Schritt 16

Nach den Qualitaetsaenderungen bestanden die acht bestehenden Testfaelle
bei 100 Hz und 1000 Hz sowohl in Debug als auch in Release: vier bestandene
CTest-Programme, insgesamt 32 erfolgreiche Testfallausfuehrungen.
Die Firmwaredateien sind gegenueber Basis-Commit `3096467` veraendert und
noch nicht committet. Clangs statische Analyse der beiden Module gegen die
Host-Stubs bei beiden Tickraten meldete keine Befunde. Details einschliesslich
Firmware-Build und Grenzen stehen in [code-quality.md](code-quality.md).


## Aktueller Validierungsstand

Die erweiterte Suite bestand mit 13 Faellen bei beiden Tickraten in Debug
und Release (52 Testfallausfuehrungen). Elektronisch ausgelesen: ESP32-D0WD-V3,
Revision 3.1 und 4 MB Flash. Der neue Firmware-Build beruecksichtigt diese
Flashgroesse. Erfolgreicher Flashvorgang und alle sechs bestaetigten
Hardware-Funktionspruefungen werden im
[Validierungsbericht](validation-report.md) gefuehrt. Die obenstehenden
urspruenglichen Hardware-Nachweise sind nicht allein durch Host-Tests erfuellt.
