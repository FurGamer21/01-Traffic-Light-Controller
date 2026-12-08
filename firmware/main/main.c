#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include <stdio.h>

#define ROT GPIO_NUM_23
#define GELB GPIO_NUM_22
#define GRUEN GPIO_NUM_21
#define TASTER GPIO_NUM_18

static void ampel(int rot, int gelb, int gruen)
{
    gpio_set_level(ROT, rot);
    gpio_set_level(GELB, gelb);
    gpio_set_level(GRUEN, gruen);
}

void app_main(void)
{
    gpio_config_t config = {
        .pin_bit_mask = (1ULL << ROT) |
                        (1ULL << GELB) |
                        (1ULL << GRUEN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE};
    gpio_config(&config);

    gpio_config_t taster_config = {
        .pin_bit_mask = (1ULL << TASTER),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE};

    gpio_config(&taster_config);

while (1)
{
    int zustand = gpio_get_level(TASTER);

    printf("Taster: %d\n", zustand);

    vTaskDelay(pdMS_TO_TICKS(200));
}
}