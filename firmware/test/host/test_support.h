#ifndef TEST_SUPPORT_H
#define TEST_SUPPORT_H
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
void host_reset(TickType_t now);
void host_button_level(int level);
int host_led_level(int pin);
const gpio_config_t *host_last_config(void);
void host_fail_config(esp_err_t error);
void host_fail_set_level_on_call(unsigned call, esp_err_t error);
unsigned host_set_level_calls(void);
void host_expect_esp_error(void (*operation)(void), esp_err_t expected);
void check(int condition, const char *expression, const char *file, int line);
#define CHECK(expression) check(!!(expression), #expression, __FILE__, __LINE__)
#endif
