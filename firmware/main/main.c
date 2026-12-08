#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include <stdbool.h>

#define ROT GPIO_NUM_23
#define GELB GPIO_NUM_22
#define GRUEN GPIO_NUM_21
#define TASTER GPIO_NUM_18

#define ENTPRELLZEIT_MS 50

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

void app_main(void)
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

    gpio_config(&config);

    // Taster als Eingang konfigurieren
    gpio_config_t taster_config = {
        .pin_bit_mask = (1ULL << TASTER),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    gpio_config(&taster_config);

    // Anfangszustand
    AmpelZustand zustand = ZUSTAND_GRUEN;

    // Zeitsteuerung
    TickType_t startzeit = xTaskGetTickCount();

    // Tasterfreigabe
    bool taster_bereit = true;

    // Variablen zur Tasterentprellung
    int letzter_rohwert = 1;
    int stabiler_taster = 1;
    TickType_t letzte_aenderung = xTaskGetTickCount();

    // Ampel startet mit Grün
    ampel(0, 0, 1);

    // Hauptschleife
    while (1)
    {
        TickType_t jetzt = xTaskGetTickCount();

        // Taster auslesen
        int rohwert = gpio_get_level(TASTER);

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

        int taster = stabiler_taster;

        // Taster nach dem Loslassen freigeben
        if (taster == 1)
        {
            taster_bereit = true;
        }

        // Neuen Tastendruck erkennen
        bool tastendruck = (taster == 0 && taster_bereit);

        if (tastendruck)
        {
            taster_bereit = false;
        }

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

        // Kurze Pause für den FreeRTOS-Scheduler
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}