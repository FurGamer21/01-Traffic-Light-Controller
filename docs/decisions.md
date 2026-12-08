# Technische Entscheidungen

Stand: 8. Dezember 2026. Die folgenden Eintraege dokumentieren bestehende
Entscheidungen nachtraeglich; das Datum bezeichnet ihre Dokumentation,
nicht zwingend den Zeitpunkt ihrer urspruenglichen Umsetzung.

| ID | Entscheidung | Begruendung | Konsequenz / Grenze |
| --- | --- | --- | --- |
| E-01 | ESP-IDF und C auf dem vorhandenen NodeMCU ESP-32S verwenden. | GPIO und FreeRTOS direkt kennenlernen und vorhandene Entwicklungsumgebung nutzen. | Board- und SDK-Konfiguration muessen dokumentiert werden; keine Arduino-Abstraktion. |
| E-02 | Ampel als FSM mit vier Zustaenden und Tickdifferenzen umsetzen. | Phasen und Uebergaenge bleiben explizit; Tasterabfrage kann waehrend der Wartezeit weiterlaufen. | Fristen werden bei Update-Aufrufen ausgewertet, kein hartes Echtzeitversprechen. |
| E-03 | Entprellung und einmaliges Druckereignis in `button.c` kapseln. | Ampellogik muss keine Rohpegel und Kontaktwechsel behandeln. | Beide Module muessen regelmaessig und in richtiger Reihenfolge aufgerufen werden. |
| E-04 | `main.c` koordiniert, `traffic_light.c` besitzt Ampelzustand und LED-Ausgabe. | Verantwortlichkeiten und oeffentliche Schnittstellen bleiben klein. | Je eine statische Modulinstanz; keine Absicherung nebenlaeufiger Aufrufe. |
| E-05 | Tastereingang mit internem Pull-up und aktiver Low-Logik betreiben. | Passt zur bestaetigten Verbindung GPIO18 gegen GND. | Pull-up wird in Firmware aktiviert; mechanisches Prellen wird separat in Software behandelt. |
| E-06 | PC-Tests kompilieren die Originalmodule gegen Host-Stubs. | Logik und Tick-Grenzen lassen sich ohne Board deterministisch pruefen, ohne Produktionscode fuer Tests umzubauen. | GPIO-/FreeRTOS-ABI und echte Laufzeiten bleiben ausserhalb dieser Tests. |
| E-07 | Host-Tests bei 100 Hz und 1000 Hz ausfuehren. | Deckt zwei unterschiedliche Zeitaufloesungen ab und erschwert unbeabsichtigte Gleichsetzung von Ticks mit Millisekunden. | Lokal konfigurierte Firmware nutzt 100 Hz; andere Konfigurationen sind nicht automatisch nachgewiesen. |
| E-08 | KiCad-Plan mit einem projektlokalen Symbol fuer die verwendeten Boardanschluesse erstellen. | Externe bestaetigte Beschaltung dokumentieren, ohne einen unbekannten Hersteller-Boardplan zu erfinden. | Logische GPIO-Namen statt physischer Stiftleistennummern; kein direktes PCB-Fertigungsmodell. |
| E-09 | Nutzerangaben, Fotobefunde und elektrische Messungen getrennt dokumentieren. | Spaetere Leser koennen nachvollziehen, worauf eine Hardwareangabe beruht. | Unbekannte Teilenummern und nicht durchgefuehrte Messungen bleiben offen. |

Quellen: [Architektur](architecture.md), [Schnittstellen](interfaces.md),
[Host-Tests](../firmware/test/host/README.md),
[Hardware-Uebersicht](../hardware/README.md).

E-10 (Schritt 16, 08.12.2026): GPIO-Ausgabefehler wie Konfigurationsfehler
mit `ESP_ERROR_CHECK` behandeln, statt Fehlercodes zu ignorieren. Das ist
eine einfache Abbruchstrategie fuer das Lernprojekt, keine Zusicherung
eines sicheren LED-Zustands bei Hardwarefehlern. Zeiten lokal benennen
und die verwendete Tickrate in `sdkconfig.defaults` festhalten.
