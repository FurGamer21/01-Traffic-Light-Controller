#include "button.h"
#include "traffic_light.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void app_main(void)
{
    traffic_light_init();
    button_init();

    while (1)
    {
        TickType_t jetzt = xTaskGetTickCount();
        bool tastendruck = button_update(jetzt);

        traffic_light_update(jetzt, tastendruck);

        // Kurze Pause für den FreeRTOS-Scheduler.
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}
