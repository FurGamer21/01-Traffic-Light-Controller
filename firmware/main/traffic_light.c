#include "traffic_light.h"
#include "driver/gpio.h"
#include "esp_err.h"
#include "freertos/task.h"

#define ROT GPIO_NUM_23
#define GELB GPIO_NUM_22
#define GRUEN GPIO_NUM_21

// Mögliche Ampelzustände
typedef enum
{
    ZUSTAND_GRUEN,
    ZUSTAND_GELB,
    ZUSTAND_ROT,
    ZUSTAND_ROT_GELB
} AmpelZustand;

// Funktion zur LED-Ansteuerung
static void ampel(int rot, int gelb, int gruen)
{
    gpio_set_level(ROT, rot);
    gpio_set_level(GELB, gelb);
    gpio_set_level(GRUEN, gruen);
}

static AmpelZustand zustand;
static TickType_t startzeit;

void traffic_light_init(void)
{
    // LEDs als Ausgänge konfigurieren
    gpio_config_t config = {
        .pin_bit_mask = (1ULL << ROT) |
                        (1ULL << GELB) |
                        (1ULL << GRUEN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    ESP_ERROR_CHECK(gpio_config(&config));

    zustand = ZUSTAND_GRUEN;
    startzeit = xTaskGetTickCount();
    ampel(0, 0, 1);
}

void traffic_light_update(TickType_t jetzt, bool tastendruck)
{
    // Zustandsmaschine
    switch (zustand)
    {
        case ZUSTAND_GRUEN:

            if (tastendruck)
            {
                ampel(0, 1, 0);
                startzeit = jetzt;
                zustand = ZUSTAND_GELB;
            }

            break;

        case ZUSTAND_GELB:

            if (jetzt - startzeit >= pdMS_TO_TICKS(1000))
            {
                ampel(1, 0, 0);
                startzeit = jetzt;
                zustand = ZUSTAND_ROT;
            }

            break;

        case ZUSTAND_ROT:

            if (jetzt - startzeit >= pdMS_TO_TICKS(5000))
            {
                ampel(1, 1, 0);
                startzeit = jetzt;
                zustand = ZUSTAND_ROT_GELB;
            }

            break;

        case ZUSTAND_ROT_GELB:

            if (jetzt - startzeit >= pdMS_TO_TICKS(1000))
            {
                ampel(0, 0, 1);
                zustand = ZUSTAND_GRUEN;
            }

            break;
    }

}
