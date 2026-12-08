#include "button.h"

#include "driver/gpio.h"
#include "esp_err.h"
#include "freertos/task.h"

#define TASTER GPIO_NUM_18
#define ENTPRELLZEIT_MS 50

// Modulinterner Zustand: nur dieses Modul darf ihn verändern.
static bool taster_bereit;
static int letzter_rohwert;
static int stabiler_taster;
static TickType_t letzte_aenderung;

void button_init(void)
{
    // Taster als Eingang konfigurieren
    const gpio_config_t taster_config = {
        .pin_bit_mask = (1ULL << TASTER),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    ESP_ERROR_CHECK(gpio_config(&taster_config));

    taster_bereit = true;
    letzter_rohwert = 1;
    stabiler_taster = 1;
    letzte_aenderung = xTaskGetTickCount();
}

bool button_update(TickType_t jetzt)
{
    // Taster auslesen
    const int rohwert = gpio_get_level(TASTER);

    // Signaländerung erkennen
    if (rohwert != letzter_rohwert)
    {
        letzte_aenderung = jetzt;
        letzter_rohwert = rohwert;
    }

    // Stabilen Tasterzustand übernehmen
    if (jetzt - letzte_aenderung >=
        pdMS_TO_TICKS(ENTPRELLZEIT_MS))
    {
        stabiler_taster = rohwert;
    }

    // Taster nach dem Loslassen freigeben
    if (stabiler_taster == 1)
    {
        taster_bereit = true;
    }

    // Neuen Tastendruck erkennen
    const bool tastendruck = (stabiler_taster == 0 && taster_bereit);

    if (tastendruck)
    {
        taster_bereit = false;
    }

    return tastendruck;
}
