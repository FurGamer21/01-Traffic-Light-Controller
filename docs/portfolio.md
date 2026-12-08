# Portfolio- und Bewerbungsnotizen

## Projekt auf einen Blick

**Traffic Light Controller - ESP32, C, ESP-IDF und FreeRTOS**

[Repository](https://github.com/FurGamer21/01-Traffic-Light-Controller) | [Quellrelease v1.0.0](https://github.com/FurGamer21/01-Traffic-Light-Controller/releases/tag/v1.0.0)

Tastergesteuerte Ampel mit expliziter Zustandsmaschine, nicht blockierender
Phasensteuerung, Softwareentprellung und getrennten Modulen fuer Anwendung,
Taster und Ampel. Der Aufbau ist mit Pinout, Stueckliste, Originalfotos und
einem editierbaren KiCad-Anschlussplan dokumentiert.

## Formulierung fuer den Lebenslauf

- ESP32-Ampelsteuerung in C mit ESP-IDF/FreeRTOS entwickelt: modulare
  Zustandsmaschine, tickbasierte Zeitsteuerung und Tasterentprellung.
- 13 Host-Testfaelle in vier Konfigurationen (100/1000 Hz, Debug/Release)
  erfolgreich ausgefuehrt; Anforderungen, Hardwareaufbau und Validierung
  mit Git und KiCad nachvollziehbar dokumentiert.

Dies sind Formulierungsvorschlaege fuer ein Lernprojekt. Im Gespraech die
eigene Arbeit und eingesetzte Hilfsmittel konkret beschreiben.

## Technische Fragen fuer das Bewerbungsgespraech

| Frage | Erklaerung anhand dieses Projekts |
| --- | --- |
| Warum eine FSM? | Vier explizite Zustaende machen LED-Ausgaben, Uebergaenge und Phasenfristen nachvollziehbar. |
| Was ist hier nicht blockierend? | Die FSM wartet nicht mit sekundenlangen Delays. Jeder Update-Aufruf prueft den vergangenen Tickabstand; die Hauptschleife fragt den Taster weiter ab. Die kurze vTaskDelay-Pause gibt dem Scheduler Zeit. |
| Warum erzeugt Halten nur ein Ereignis? | Das Tastermodul setzt die Freigabe nach einem erkannten Druck zurueck. Erst ein stabil entprelltes Loslassen gibt den naechsten Druck frei. |
| Wie funktioniert die Entprellung? | Jede beobachtete Rohsignalaenderung startet die 50-ms-Frist neu. Erst ein danach stabiler Wert wird uebernommen. Abtastung und Scheduling beeinflussen die reale Erkennungszeit. |
| Warum sind Ticks keine Millisekunden? | Bei 100 Hz entspricht ein Tick 10 ms. pdMS_TO_TICKS rechnet die Zeitvorgaben um; Tests bei zwei Tickraten pruefen diese Trennung. |
| Wie wird Tick-Ueberlauf behandelt? | Unsigned Differenzen jetzt minus startzeit funktionieren ueber einen normalen Ueberlauf hinweg, solange die relevanten Intervalle unter einer vollen Periode liegen. |
| Was beweisen die Host-Tests? | Die Originalmodule laufen gegen GPIO-/Zeit-Stubs. Zeitgrenzen, Abfolgen und Fehlerbehandlung lassen sich reproduzierbar pruefen. Echte Treiber, elektrische Eigenschaften und Scheduler-Laufzeiten werden damit nicht nachgewiesen. |
| Sind es 52 unterschiedliche Tests? | Nein. 13 Testfunktionen laufen bei zwei Tickraten in zwei Buildvarianten: 13 mal 2 mal 2 ergibt 52 Testfallausfuehrungen. |
| Was passiert bei einem GPIO-Fehler? | ESP_ERROR_CHECK behandelt den Fehler, statt ihn zu ignorieren. Host-Tests pruefen diesen Aufruf und das Stoppen weiterer Ausgaben; ein sicherer Hardwarezustand oder echter Panic-/Neustartpfad wird nicht zugesichert. |
| Warum ist der Schaltplan ein Anschlussmodell? | Die verwendeten GPIOs sind bestaetigt, der genaue Boardhersteller ist offen. Der Plan bildet deshalb die externe Beschaltung ohne erfundene interne Boarddetails ab. |

## Nachweise zum Zeigen

- [Architektur und Zustandsdiagramm](architecture.md)
- [Testfaelle und Anforderungen](test-plan.md)
- [Validierungsbericht mit sechs Nutzer-Hardwarepruefungen](validation-report.md)
- [KiCad-Schaltplan und PDF](../hardware/schematics/README.md)
- [Aufbau-Fotos](../hardware/photos/README.md)

Die manuell bestaetigten Zeiten sind qualitative Beobachtungen. Als
moegliche Weiterentwicklung lassen sich quantitative Messungen, eine
vollstaendige Bauteilidentifikation und automatisierte CI-Laeufe erklaeren;
sie werden hier nicht als bereits erledigt dargestellt.
