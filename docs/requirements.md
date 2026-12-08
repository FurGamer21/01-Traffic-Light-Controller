# Anforderungen

Stand: 8. Dezember 2026. Diese Anforderungen beschreiben den aktuellen
Traffic Light Controller auf Grundlage des Firmwarecodes und der Roadmap.
Das Projekt ist ein Lern- und Portfolioprojekt; eine Freigabe fuer den
oeffentlichen Strassenverkehr ist kein Projektziel.

## Begriffe und Zeitmodell

Ein Tastendruck ist ein einmaliges, entprelltes Ereignis von `button_update()`.
GPIO 18 ist im Code aktiv-low mit internem Pull-up konfiguriert.
Die im Code verwendeten LED-Ausgaenge sind Rot = GPIO 23, Gelb = GPIO 22,
Gruen = GPIO 21. Der Nutzer hat diese Signalverbindungen durch
Leitungsverfolgung bestaetigt; die elektrischen Grenzen stehen in der Hardwaredokumentation.

Zeitangaben werden mit `pdMS_TO_TICKS()` in FreeRTOS-Ticks umgerechnet.
Ein Fristablauf fuehrt beim ersten nachfolgenden `traffic_light_update()`
zum Wechsel, nicht durch einen eigenen Timer exakt zur angegebenen Millisekunde.
Jede neue Phase beginnt zum Zeitpunkt des tatsaechlichen Wechsels.
Pro Update erfolgt hoechstens ein Zustandswechsel; verspaetete Updates
ueberspringen keine Phasen. Der Hauptloop fordert eine Pause von 20 ms an;
dies ist keine garantierte maximale Reaktionszeit unter realem Scheduling.

## Funktionale Anforderungen

| ID | Anforderung und Abnahmekriterium | Nachweis |
| --- | --- | --- |
| F-01 | Nach erfolgreicher Initialisierung ist nur Gruen aktiv. Ohne Tastendruck bleibt dieser Zustand erhalten. | T-01 |
| F-02 | Ein entprellter Tastendruck in Gruen startet Gelb. Der Ablauf lautet Gruen -> Gelb -> Rot -> Rot-Gelb -> Gruen, mit LED-Kombinationen 001 -> 010 -> 100 -> 110 -> 001 (Reihenfolge Rot/Gelb/Gruen). | T-02, T-08 |
| F-03 | Gelb und Rot-Gelb dauern jeweils mindestens die umgerechneten 1000 ms, Rot mindestens die umgerechneten 5000 ms. Einen Tick vor Ablauf bleibt die Phase bestehen; beim Aufruf genau an der Grenze wechselt sie. | T-02 |
| F-04 | Tastendruckereignisse in Gelb, Rot und Rot-Gelb starten keinen neuen Zyklus und setzen keine laufende Frist zurueck. Sie werden nicht fuer spaeter gespeichert. Nach Rueckkehr zu Gruen kann ein neues Ereignis einen neuen Zyklus starten. | T-02, T-09 |
| F-05 | Ein Rohsignalwechsel des Tasters wird erst nach mindestens umgerechneten 50 ms ohne weitere beobachtete Rohsignalwechsel als stabil uebernommen. Ein erneuter Wechsel startet die Entprellfrist neu. | T-04, T-05 |
| F-06 | Ein stabiler Druck erzeugt genau einmal `true`. Weiteres Halten erzeugt kein neues Ereignis. Ein stabil entprelltes Loslassen gibt den naechsten Druck frei; zu kurzes Loslassen tut dies nicht. | T-04, T-05, T-08 |
| F-07 | `traffic_light_init()` stellt auch nach einem begonnenen Zyklus Gruen wieder her. `button_init()` setzt die Entprellung und Ereignisfreigabe zurueck. | T-02, T-07 |
| F-08 | Der Taster wird auch waehrend eines Ampelzyklus regelmaessig abgefragt. Ein dauerhaft gehaltener Taster loest nach Zyklusende keinen zweiten Zyklus aus. | Codepruefung `main.c`, T-08; reales Scheduling H-02 offen |
| F-09 | Ist der Taster beim Einschalten bereits gedrueckt, startet nach mindestens 50 ms beobachteter Entprellung einmalig ein Zyklus. Weiteres Halten erzeugt keinen zweiten Zyklus. Vom Nutzer am 08.12.2026 festgelegt. | T-11, T-08 |

## Nicht funktionale Anforderungen

| ID | Anforderung und Abnahmekriterium | Nachweis |
| --- | --- | --- |
| N-01 | Die Update-Funktionen warten nicht aktiv auf Zeitablauf und enthalten keine blockierende Wartefunktion. Die Anwendung gibt zwischen den Updates mit `vTaskDelay()` Rechenzeit frei. Eine maximale Ausfuehrungszeit ist bislang nicht festgelegt. | Codepruefung; Messung am Board H-02 offen |
| N-02 | Zeitvergleiche funktionieren ueber einen unsigned 32-Bit-Tick-Ueberlauf hinweg. Voraussetzung: Die zu pruefenden Intervalle und Aufrufabstaende liegen unter einer vollen Tickperiode. | T-03, T-06 fuer die dokumentierten Grenzfaelle |
| N-03 | Ampel- und Tasterlogik lassen sich als unveraenderte Originalmodule ohne ESP32 auf dem Host bauen und testen. GPIO und Zeitquelle werden nur fuer den Host ersetzt. | CMake-Build, T-01 bis T-13 |
| N-04 | Alle Host-Testfaelle bestehen bei 100 Hz und 1000 Hz Tickrate. Fehlgeschlagene Pruefungen liefern einen Fehlercode, auch wenn Standard-Assertions deaktiviert sind. | Debug- und Release-CTest-Laeufe bestanden; siehe [Qualitaetsbericht](code-quality.md). |
| N-05 | Host-Testcode und eingebundene Module bauen als C11 mit aktivierten strengen Compilerwarnungen ohne Warnungen. | Erfolgreiche Clang-Debug-/Release-Builds mit `-Wall -Wextra -Werror -pedantic` |
| N-06 | Ein dokumentierter Testlauf nennt Datum, Umgebung, getesteten Firmwarestand, Teststand, Ergebnis und Grenzen. Hardware-Nachweise nennen zusaetzlich Board, SDK-Version und Messbedingungen. | [Testplan und Ergebnisse](test-plan.md) und [Validierungsbericht](validation-report.md); qualitative Hardwarebeobachtungen dokumentiert |
| N-07 | Nicht erfolgreiche GPIO-Konfigurationen und LED-Pegelausgaben muessen an ESP_ERROR_CHECK uebergeben werden; weitere Ausgaben dieses Aufrufs werden dann nicht fortgesetzt. Kein garantierter sicherer LED-Zustand und kein getesteter realer Neustart. | T-12, T-13 mit Host-Fehlerhandler |

## Offene Festlegungen und Grenzen

- Board, SDK-Version und konfigurierte Tickrate stehen in
  [environment.md](environment.md); exakter Boardhersteller/Modultyp bleiben offen.
- Die Signalverbindungen sind in [pinout.md](../hardware/pinout.md) vom Nutzer
  bestaetigt. Elektrische Messungen und Versorgungseigenschaften bleiben offen.
- Quantitative reale Timing-Toleranzen, maximale Loop-Verzoegerung und
  ein definierter sicherer Hardwarezustand bei Treiberfehlern sind nicht festgelegt.
  Die implementierte Fehlerbehandlung ist durch N-07 begrenzt.
- Host-Tests bestaetigen weder elektrische Sicherheit noch reale
  Scheduling-Eigenschaften. Die verbleibenden Nachweise stehen im Testplan.
