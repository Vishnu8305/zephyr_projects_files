#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/util.h>   // for ARRAY_SIZE

#define SLEEP_TIME_MS 500
#define ALL_ON_TIME_MS 800

/* Bind LED nodes from Devicetree */
static const struct gpio_dt_spec leds[] = {
    GPIO_DT_SPEC_GET(DT_NODELABEL(led0), gpios),
    GPIO_DT_SPEC_GET(DT_NODELABEL(led1), gpios),
    GPIO_DT_SPEC_GET(DT_NODELABEL(led2), gpios),
    GPIO_DT_SPEC_GET(DT_NODELABEL(led3), gpios),
};

void main(void)
{
    printk("ESP32 LED chase + all-on + countdown\n");

    /* Configure LEDs as outputs */
    for (int i = 0; i < ARRAY_SIZE(leds); i++) {
        if (!device_is_ready(leds[i].port)) {
            printk("Error: LED %d device not ready\n", i);
            return;
        }
        gpio_pin_configure_dt(&leds[i], GPIO_OUTPUT_INACTIVE);
    }

    while (1) {
        /* Count up: LED0 → LED3 */
        for (int i = 0; i < ARRAY_SIZE(leds); i++) {
            gpio_pin_set_dt(&leds[i], 1);
            k_msleep(SLEEP_TIME_MS);
            gpio_pin_set_dt(&leds[i], 0);
        }

        /* All ON, then all OFF */
        for (int i = 0; i < ARRAY_SIZE(leds); i++) {
            gpio_pin_set_dt(&leds[i], 1);
        }
        k_msleep(ALL_ON_TIME_MS);
        for (int i = 0; i < ARRAY_SIZE(leds); i++) {
            gpio_pin_set_dt(&leds[i], 0);
        }

        /* Count down: LED3 → LED0 */
        for (int i = ARRAY_SIZE(leds) - 1; i >= 0; i--) {
            gpio_pin_set_dt(&leds[i], 1);
            k_msleep(SLEEP_TIME_MS);
            gpio_pin_set_dt(&leds[i], 0);
        }
    }
}

