# Softwarearchitektur und Zustandsmaschine

Stand: 8. Dezember 2026. Beschreibt die aktuelle Implementierung in
`firmware/main` in Quellrelease v1.0.0. Implementierungsbasis `3096467`
mit den Qualitaetsaenderungen aus Schritt 16; siehe [Pruefbericht](code-quality.md).

## Verantwortlichkeiten

```mermaid
flowchart LR
    GPIO18["GPIO18: Taster, aktiv-low"] --> B["button.c\nEntprellung und einmaliges Ereignis"]
    CLOCK["FreeRTOS-Tickquelle"] --> MAIN["main.c / app_main\nEin Tickwert je Schleifendurchlauf"]
    MAIN -->|jetzt| B
    B -->|tastendruck| MAIN
    MAIN -->|jetzt und tastendruck| FSM["traffic_light.c\nFSM und Phasenzeiten"]
    FSM --> LEDS["GPIO23 / 22 / 21\nRot / Gelb / Gruen"]
    MAIN --> DELAY["vTaskDelay\n20 ms in Ticks"]
```

`app_main()` initialisiert zuerst die Ampel, dann den Taster. In der
Endlosschleife liest es einmal `xTaskGetTickCount()`, fragt `button_update()`
ab und uebergibt dessen Ereignis zusammen mit demselben Tickwert an
`traffic_light_update()`. Anschliessend folgt die Schedulerpause.
Die Anwendung erstellt keine weiteren eigenen Tasks, Queues oder Interrupts.

`button.c` besitzt vier modulinterne `static`-Variablen: Freigabe fuer einen
neuen Druck, letzten Rohwert, stabilen Tasterwert und Tick der letzten
beobachteten Aenderung. Es liefert ein boolesches Ereignis, keinen dauerhaft
gehaltenen Pegel. Die Freigabe erfolgt erst nach entprelltem Loslassen.

`traffic_light.c` besitzt Zustand und Phasenstart als modulinterne
`static`-Variablen. Nur dieses Modul schreibt die drei LED-Ausgaenge.
Es kennt die Entprellung nicht und erhaelt bereits aufbereitete Ereignisse.

## Zustandsdiagramm

```mermaid
stateDiagram-v2
    [*] --> Gruen: traffic_light_init
    Gruen --> Gelb: tastendruck == true
    Gelb --> Rot: seit Phasenstart mindestens 1000 ms in Ticks
    Rot --> RotGelb: seit Phasenstart mindestens 5000 ms in Ticks
    RotGelb --> Gruen: seit Phasenstart mindestens 1000 ms in Ticks
```

| Zustand | Rot | Gelb | Gruen | Verhalten |
| --- | --- | --- | --- | --- |
| Gruen | 0 | 0 | 1 | Auf Ereignis warten, keine eigene Zeitfrist |
| Gelb | 0 | 1 | 0 | Nach mindestens 1 s weiter zu Rot |
| Rot | 1 | 0 | 0 | Nach mindestens 5 s weiter zu Rot-Gelb |
| Rot-Gelb | 1 | 1 | 0 | Nach mindestens 1 s zurueck zu Gruen |

Die Zeitwerte sind die mit `pdMS_TO_TICKS()` umgerechneten Fristen. In jedem
zeitgesteuerten Zustand wird `jetzt - startzeit` verglichen. Ein Wechsel
erfolgt erst beim naechsten Aufruf nach Fristablauf. Die neue Startzeit ist
der tatsaechliche Wechseltick; ein verspaeteter Aufruf ueberspringt keine
Phasen. Pro Aufruf erfolgt maximal ein Zustandswechsel.

In Gelb, Rot und Rot-Gelb werden Ereignisse ignoriert und nicht gespeichert.
Deshalb muss der Taster waehrend des gesamten Zyklus weiter abgefragt werden.
Wuerde die Abfrage pausieren, koennte ein alter Druck erst nach Zyklusende
erkannt werden. Die aktuelle Hauptschleife fragt das Modul immer ab.

## Zeitaufloesung und Entprellung

Die lokale Firmwarekonfiguration nutzt 100 Hz: ein Tick entspricht 10 ms,
50 ms Entprellzeit entsprechen 5 Ticks, 20 ms Pause 2 Ticks. Die Entprellfrist
beginnt mit dem beobachteten Rohsignalwechsel, nicht mit einer hardwareseitig
gemessenen Kontaktflanke. Durch Abtastung und Scheduling kann die Erkennung
spaeter als 50 ms nach dem realen Druecken erfolgen.

Unsigned Tickdifferenzen erlauben Zeitvergleiche ueber einen Tick-Ueberlauf.
Die Host-Tests modellieren dafuer unsigned 32-Bit-Ticks. Mehrere vollstaendige
Ueberlaeufe zwischen relevanten Aufrufen werden nicht unterstuetzt.

## Host-Testarchitektur und Grenzen

```mermaid
flowchart LR
    RUN["test_main.c\nFaelle und CHECK-Pruefungen"] --> MOD["Originalmodule\nbutton.c und traffic_light.c"]
    RUN --> SIM["test_support.c\nGPIO-Pegel und Tickquelle"]
    MOD --> SIM
    HDR["stubs/\nHost-Header fuer ESP-IDF und FreeRTOS"] -.-> MOD
```

Die Abstraktion erfolgt durch andere Header und Ersatzfunktionen beim
Host-Build. Im Produktionscode gibt es derzeit keine vollstaendige Trennung
zwischen Logik und Treibern; beide Module binden direkt GPIO-/FreeRTOS-APIs
ein. Die Host-Tests pruefen die C-Logik, nicht Treiber-ABI oder Scheduler.

Die Module enthalten genau eine globale Instanz ihres Zustands und sind
fuer den seriellen Aufruf aus derselben Anwendungsschleife vorgesehen.
Nebenlaeufige Aufrufe sind nicht abgesichert. Initialisierung wird geprueft
(`ESP_ERROR_CHECK(gpio_config(...))`); seit Schritt 16 werden auch alle
LED-Pegelausgaben mit `ESP_ERROR_CHECK(gpio_set_level(...))` geprueft.
Ein Treiberfehler wird nicht mehr still uebergangen. Das ist keine Garantie
fuer einen definierten sicheren LED-Zustand bei Hardwarefehlern.

Zuordnung zu Anforderungen und Testergebnissen: [Testplan](test-plan.md).
