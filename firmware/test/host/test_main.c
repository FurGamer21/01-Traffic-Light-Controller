#include <stdio.h>
#include <stdint.h>
#include "traffic_light.h"
#include "button.h"
#include "test_support.h"

static void leds(int red, int yellow, int green)
{
    CHECK(host_led_level(GPIO_NUM_23) == red);
    CHECK(host_led_level(GPIO_NUM_22) == yellow);
    CHECK(host_led_level(GPIO_NUM_21) == green);
}

static void traffic_init(void)
{
    host_reset(123);
    traffic_light_init();
    leds(0, 0, 1);
    const gpio_config_t *config = host_last_config();
    CHECK(config->pin_bit_mask == ((1ULL << 21) | (1ULL << 22) | (1ULL << 23)));
    CHECK(config->mode == GPIO_MODE_OUTPUT);
    traffic_light_update(123 + pdMS_TO_TICKS(60000), false);
    leds(0, 0, 1);
}

/* Check one tick before and exactly at each deadline, also across wraparound.
   Repeated requests during the cycle must not restart any timer. */
static void traffic_cycle(TickType_t start)
{
    host_reset(start);
    traffic_light_init();
    traffic_light_update(start, true);
    leds(0, 1, 0);
    traffic_light_update(start + pdMS_TO_TICKS(1000) - 1, true);
    leds(0, 1, 0);
    start += pdMS_TO_TICKS(1000);
    traffic_light_update(start, true);
    leds(1, 0, 0);
    traffic_light_update(start + pdMS_TO_TICKS(5000) - 1, true);
    leds(1, 0, 0);
    start += pdMS_TO_TICKS(5000);
    traffic_light_update(start, true);
    leds(1, 1, 0);
    traffic_light_update(start + pdMS_TO_TICKS(1000) - 1, true);
    leds(1, 1, 0);
    start += pdMS_TO_TICKS(1000);
    traffic_light_update(start, true);
    leds(0, 0, 1);
    traffic_light_update(start + 1, false);
    leds(0, 0, 1);
    traffic_light_update(start + 2, true);
    leds(0, 1, 0);
    traffic_light_init();
    leds(0, 0, 1);
}

static void traffic_boundaries(void) { traffic_cycle(100); }
static void traffic_wrap(void)
{
    traffic_cycle(UINT32_MAX - pdMS_TO_TICKS(500));
    traffic_cycle(UINT32_MAX - pdMS_TO_TICKS(2000));
    traffic_cycle(UINT32_MAX - pdMS_TO_TICKS(6500));
}

static void button_press(TickType_t start)
{
    host_button_level(0);
    CHECK(!button_update(start));
    CHECK(!button_update(start + pdMS_TO_TICKS(50) - 1));
    CHECK(button_update(start + pdMS_TO_TICKS(50)));
    CHECK(!button_update(start + pdMS_TO_TICKS(50)));
    CHECK(!button_update(start + pdMS_TO_TICKS(1000)));
}

static void button_boundaries(void)
{
    host_reset(10);
    button_init();
    CHECK(host_last_config()->pin_bit_mask == (1ULL << 18));
    CHECK(host_last_config()->mode == GPIO_MODE_INPUT);
    CHECK(host_last_config()->pull_up_en == GPIO_PULLUP_ENABLE);
    CHECK(!button_update(10));
    button_press(20);
    TickType_t release = 20 + pdMS_TO_TICKS(1100);
    host_button_level(1);
    CHECK(!button_update(release));
    CHECK(!button_update(release + pdMS_TO_TICKS(50) - 1));
    CHECK(!button_update(release + pdMS_TO_TICKS(50)));
    button_press(release + pdMS_TO_TICKS(100));
}

static void button_bounce(void)
{
    host_reset(0);
    button_init();
    host_button_level(0);
    CHECK(!button_update(0));
    host_button_level(1);
    CHECK(!button_update(pdMS_TO_TICKS(20)));
    host_button_level(0);
    CHECK(!button_update(pdMS_TO_TICKS(40)));
    CHECK(!button_update(pdMS_TO_TICKS(90) - 1));
    CHECK(button_update(pdMS_TO_TICKS(90)));
    /* A short release must not rearm the button. */
    host_button_level(1);
    CHECK(!button_update(pdMS_TO_TICKS(100)));
    host_button_level(0);
    CHECK(!button_update(pdMS_TO_TICKS(120)));
    CHECK(!button_update(pdMS_TO_TICKS(200)));
}

static void button_wrap(void)
{
    TickType_t start = UINT32_MAX - pdMS_TO_TICKS(20);
    host_reset(start);
    button_init();
    button_press(start);
}

static void button_reset(void)
{
    host_reset(0);
    button_init();
    button_press(0);
    button_init();
    button_press(pdMS_TO_TICKS(2000));
}

static void integration(void)
{
    host_reset(0);
    button_init();
    traffic_light_init();
    host_button_level(0);
    traffic_light_update(0, button_update(0));
    leds(0, 0, 1);
    TickType_t t = pdMS_TO_TICKS(50);
    traffic_light_update(t, button_update(t));
    leds(0, 1, 0);
    t += pdMS_TO_TICKS(1000);
    traffic_light_update(t, button_update(t));
    leds(1, 0, 0);
    t += pdMS_TO_TICKS(5000);
    traffic_light_update(t, button_update(t));
    leds(1, 1, 0);
    t += pdMS_TO_TICKS(1000);
    traffic_light_update(t, button_update(t));
    leds(0, 0, 1);
    traffic_light_update(t + pdMS_TO_TICKS(1000), button_update(t + pdMS_TO_TICKS(1000)));
    leds(0, 0, 1);
}


static void busy_phase_presses(void)
{
    /* Each busy phase receives a real debounced event which is released
       before green. Checking every sample catches timer resets and queues. */
    const unsigned busy_press_ms[] = {200, 1500, 6200};
    for (unsigned phase = 0; phase < 3; ++phase) {
        host_reset(0);
        button_init();
        traffic_light_init();
        unsigned events = 0;
        for (unsigned ms = 0; ms <= 8500; ms += 20) {
            const unsigned press = busy_press_ms[phase];
            host_button_level((ms < 100 || (ms >= press && ms < press + 100)) ? 0 : 1);
            const TickType_t now = pdMS_TO_TICKS(ms);
            const bool event = button_update(now);
            if (event) ++events;
            traffic_light_update(now, event);
            if (ms < 60) leds(0, 0, 1);
            else if (ms < 1060) leds(0, 1, 0);
            else if (ms < 6060) leds(1, 0, 0);
            else if (ms < 7060) leds(1, 1, 0);
            else leds(0, 0, 1);
        }
        CHECK(events == 2);
        host_button_level(0);
        TickType_t now = pdMS_TO_TICKS(8600);
        CHECK(!button_update(now));
        now = pdMS_TO_TICKS(8660);
        const bool event = button_update(now);
        CHECK(event);
        traffic_light_update(now, event);
        leds(0, 1, 0);
    }
}

static void late_updates(void)
{
    host_reset(0);
    traffic_light_init();
    traffic_light_update(0, true);
    leds(0, 1, 0);
    const TickType_t late = pdMS_TO_TICKS(20000);
    traffic_light_update(late, false);
    leds(1, 0, 0); /* One transition, not several skipped phases. */
    traffic_light_update(late, false);
    leds(1, 0, 0);
    traffic_light_update(late + pdMS_TO_TICKS(5000) - 1, false);
    leds(1, 0, 0);
    traffic_light_update(late + pdMS_TO_TICKS(5000), false);
    leds(1, 1, 0);
    traffic_light_update(late + pdMS_TO_TICKS(7000), false);
    leds(0, 0, 1);
}

static void held_at_start(void)
{
    host_reset(0);
    host_button_level(0); /* Held before initialization. */
    button_init();
    traffic_light_init();
    traffic_light_update(0, button_update(0));
    leds(0, 0, 1);
    const TickType_t deadline = pdMS_TO_TICKS(50);
    traffic_light_update(deadline - 1, button_update(deadline - 1));
    leds(0, 0, 1);
    traffic_light_update(deadline, button_update(deadline));
    leds(0, 1, 0);
    CHECK(!button_update(deadline + 1));
}

static void initialization_errors(void)
{
    const esp_err_t injected_error = -7;
    host_reset(0);
    host_fail_config(injected_error);
    host_expect_esp_error(button_init, injected_error);
    host_reset(0);
    host_fail_config(injected_error);
    host_expect_esp_error(traffic_light_init, injected_error);
    CHECK(host_set_level_calls() == 0);
}

static void start_cycle(void) { traffic_light_update(pdMS_TO_TICKS(100), true); }

static void output_errors(void)
{
    const esp_err_t injected_error = -8;
    for (unsigned attempt = 1; attempt <= 3; ++attempt) {
        host_reset(0);
        host_fail_set_level_on_call(attempt, injected_error);
        host_expect_esp_error(traffic_light_init, injected_error);
        CHECK(host_set_level_calls() == attempt);
        host_reset(0);
        traffic_light_init();
        host_fail_set_level_on_call(attempt, injected_error);
        host_expect_esp_error(start_cycle, injected_error);
        CHECK(host_set_level_calls() == attempt);
    }
}

int main(void)
{
    const struct { const char *name; void (*run)(void); } tests[] = {
        {"traffic initialization", traffic_init},
        {"traffic deadlines and ignored requests", traffic_boundaries},
        {"traffic tick wraparound", traffic_wrap},
        {"button debounce, hold and release", button_boundaries},
        {"button bounce and short release", button_bounce},
        {"button tick wraparound", button_wrap},
        {"button reinitialization", button_reset},
        {"held button with complete traffic cycle", integration},
        {"short presses in all busy phases", busy_phase_presses},
        {"late updates preserve complete phases", late_updates},
        {"held button at startup", held_at_start},
        {"GPIO initialization error handling", initialization_errors},
        {"GPIO output error handling", output_errors}
    };
    const unsigned test_count = (unsigned)(sizeof tests / sizeof tests[0]);
    for (unsigned i = 0; i < test_count; ++i) {
        tests[i].run();
        printf("PASS: %s\n", tests[i].name);
    }
    printf("%u test cases passed (%d Hz).\n", test_count, HOST_TICK_HZ);
    return 0;
}
