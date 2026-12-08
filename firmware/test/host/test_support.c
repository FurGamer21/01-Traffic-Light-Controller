#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <setjmp.h>
#include "test_support.h"
#include "freertos/task.h"

static TickType_t ticks;
static int levels[24];
static gpio_config_t last_config;
static esp_err_t config_error;
static esp_err_t level_error;
static unsigned level_attempts;
static unsigned failed_level_attempt;
static bool expecting_error;
static esp_err_t caught_error;
static jmp_buf error_jump;

void check(int condition, const char *expression, const char *file, int line)
{
    if (!condition) {
        fprintf(stderr, "%s:%d: FAILED: %s\n", file, line, expression);
        exit(EXIT_FAILURE);
    }
}

void host_reset(TickType_t now)
{
    ticks = now;
    config_error = ESP_OK;
    level_error = ESP_OK;
    level_attempts = 0;
    failed_level_attempt = 0;
    for (unsigned i = 0; i < sizeof levels / sizeof levels[0]; ++i) levels[i] = 0;
    levels[GPIO_NUM_18] = 1;
    last_config = (gpio_config_t){0};
}

void host_button_level(int level) { levels[GPIO_NUM_18] = level; }
int host_led_level(int pin) { CHECK(pin >= 0 && pin < 24); return levels[pin]; }
const gpio_config_t *host_last_config(void) { return &last_config; }
TickType_t xTaskGetTickCount(void) { return ticks; }
esp_err_t gpio_config(const gpio_config_t *config)
{
    if (config_error != ESP_OK) return config_error;
    last_config = *config;
    return ESP_OK;
}
esp_err_t gpio_set_level(int pin, uint32_t level)
{
    CHECK(pin >= 0 && pin < 24);
    CHECK(level <= 1);
    ++level_attempts;
    if (level_attempts == failed_level_attempt) return level_error;
    levels[pin] = (int)level;
    return ESP_OK;
}
int gpio_get_level(int pin) { CHECK(pin == GPIO_NUM_18); return levels[pin]; }

void host_fail_config(esp_err_t error) { config_error = error; }
void host_fail_set_level_on_call(unsigned call, esp_err_t error)
{
    CHECK(call > 0);
    CHECK(error != ESP_OK);
    level_attempts = 0;
    failed_level_attempt = call;
    level_error = error;
}
unsigned host_set_level_calls(void) { return level_attempts; }

/* Trap only errors explicitly expected by a test. Unexpected errors still abort.
   This observes ESP_ERROR_CHECK use, not the real ESP-IDF panic/reboot handler. */
void host_esp_error_check(esp_err_t error)
{
    if (error == ESP_OK) return;
    if (expecting_error) {
        caught_error = error;
        longjmp(error_jump, 1);
    }
    abort();
}

void host_expect_esp_error(void (*operation)(void), esp_err_t expected)
{
    CHECK(!expecting_error);
    CHECK(expected != ESP_OK);
    expecting_error = true;
    caught_error = ESP_OK;
    if (setjmp(error_jump) == 0) {
        operation();
        expecting_error = false;
        CHECK(0 && "Expected ESP_ERROR_CHECK did not occur");
    }
    expecting_error = false;
    CHECK(caught_error == expected);
}
