#ifndef TRAFFIC_LIGHT_H
#define TRAFFIC_LIGHT_H

#include <stdbool.h>
#include "freertos/FreeRTOS.h"

// Konfiguriert die LEDs und startet die Ampel im grünen Zustand.
void traffic_light_init(void);

// Führt die nicht blockierende Zustandsmaschine aus.
// Tastendrücke werden ausschließlich im grünen Zustand angenommen.
void traffic_light_update(TickType_t jetzt, bool tastendruck);

#endif
