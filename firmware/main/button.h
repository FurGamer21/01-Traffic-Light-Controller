#ifndef BUTTON_H
#define BUTTON_H

#include <stdbool.h>
#include "freertos/FreeRTOS.h"

// Konfiguriert GPIO 18 mit internem Pull-up und setzt die Entprellung zurück.
void button_init(void);

// Regelmäßig mit dem aktuellen Tick aufrufen, auch während eines Ampelzyklus.
// Liefert pro entprelltem Tastendruck genau einmal true.
bool button_update(TickType_t jetzt);

#endif
