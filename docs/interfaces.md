# Modulschnittstellen

Stand: 8. Dezember 2026. Header:
[button.h](../firmware/main/button.h),
[traffic_light.h](../firmware/main/traffic_light.h).

## Aufrufvertrag

Die Funktionen sind fuer eine einzelne Anwendungsschleife vorgesehen.
Jedes Modul muss vor seinem ersten Update initialisiert werden.
`jetzt` ist ein monoton fortschreitender FreeRTOS-`TickType_t`-Wert aus
`xTaskGetTickCount()` einschliesslich des normalen unsigned Ueberlaufs.
Er ist keine Millisekundenangabe. Pro Durchlauf denselben Tickwert fuer
beide Updates verwenden und `button_update()` zuerst aufrufen.

## Tastermodul

### `void button_init(void)`

Konfiguriert GPIO18 als Eingang mit internem Pull-up. Setzt die Freigabe
fuer ein Ereignis, Roh- und stabilen Wert auf losgelassen (High) sowie den
Zeitbezug zurueck. Liest den realen Tasterpegel dabei nicht ein.
Ein Fehler von `gpio_config()` loest `ESP_ERROR_CHECK` aus; es wird kein
Fehlercode an den Aufrufer zurueckgegeben.

### `bool button_update(TickType_t jetzt)`

Liest den aktuellen Rohpegel. Bei beobachtetem Wechsel startet es eine neue
50-ms-Entprellfrist in Ticks. Erst nach dieser Frist wird der Rohwert als
stabil uebernommen. Liefert beim stabilen Druck einmal `true`, danach beim
Halten `false`. Ein stabil entprelltes Loslassen gibt den naechsten Druck frei.
Auch waehrend des Ampelzyklus regelmaessig aufrufen; das Ereignis wird nicht
im Modul fuer eine spaetere Abfrage gespeichert.

Nach Initialisierung bei bereits gehaltenem Taster startet der erste
Update-Aufruf die Entprellfrist und kann danach ein Ereignis ausloesen.
Dieses Startverhalten wurde am 08.12.2026 vom Nutzer festgelegt und ist
als F-09 in den [Anforderungen](requirements.md) sowie durch T-11 abgesichert.

## Ampelmodul

### `void traffic_light_init(void)`

Konfiguriert GPIO23, GPIO22 und GPIO21 als Ausgaenge. Setzt den Zustand auf
Gruen, speichert den aktuellen Tick und schaltet nur Gruen ein. Eine erneute
Initialisierung bricht einen laufenden Zyklus ab. Ein Konfigurationsfehler
loest `ESP_ERROR_CHECK` aus. Seit Schritt 16 werden auch die
`gpio_set_level()`-Rueckgabewerte mit `ESP_ERROR_CHECK` geprueft.
Auch ein Update, das LEDs umschaltet, kann diesen Fehlerpfad ausloesen.
Die Anwendung erhaelt keinen Fehlercode; es wird kein garantierter
Ausgangszustand fuer den Fehlerfall zugesichert.

### `void traffic_light_update(TickType_t jetzt, bool tastendruck)`

Fuehrt genau einen Schritt der FSM aus. In Gruen startet `true` sofort Gelb.
In den anderen Zustaenden wird `tastendruck` ignoriert. Nach Ablauf der
jeweiligen Phasenfrist schaltet der Aufruf zur naechsten LED-Kombination.
Es gibt keinen Zustands-Rueckgabewert und keine oeffentliche Abfragefunktion.
Die Host-Tests beobachten deshalb die simulierten LED-Ausgaenge.

Der Parameter erwartet ein Ereignis, keinen rohen Tasterpegel. Ein Aufrufer,
der dauerhaft `true` liefert, kann nach Rueckkehr zu Gruen einen neuen
Zyklus starten. Dass ein gehaltener physischer Taster dies nicht tut,
gewaehrleistet das vorgelagerte Tastermodul.

## Zusammenspiel

Auszug aus der vorhandenen Anwendung, ohne Warte- oder Fehlerbehandlung
zu veraendern:

```c
TickType_t jetzt = xTaskGetTickCount();
bool tastendruck = button_update(jetzt);
traffic_light_update(jetzt, tastendruck);
vTaskDelay(pdMS_TO_TICKS(20));
```

Die Update-Funktionen enthalten keine blockierende Warteoperation.
Beide Module speichern ihren Zustand intern in `static`-Variablen;
mehrere Ampeln/Taster und nebenlaeufige Aufrufe werden durch diese API
nicht unterstuetzt.
