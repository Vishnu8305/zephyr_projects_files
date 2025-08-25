#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/util.h>

#define DEBOUNCE_DELAY_MS 50

/* Bind LED and Button from Devicetree */
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_NODELABEL(led0), gpios);
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(DT_NODELABEL(button0), gpios);

void main(void)
{
    int ret;

    printk("ESP32 Button + LED Example\n");

    if (!device_is_ready(led.port)) {
        printk("Error: LED device not ready\n");
        return;
    }
    if (!device_is_ready(button.port)) {
        printk("Error: Button device not ready\n");
        return;
    }

    /* Configure LED as output, initially OFF */
    ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    if (ret < 0) {
        printk("Error %d: Failed to configure LED\n", ret);
        return;
    }

    /* Configure Button as input with pull-up (active low) */
    ret = gpio_pin_configure_dt(&button, GPIO_INPUT | GPIO_PULL_UP);
    if (ret < 0) {
        printk("Error %d: Failed to configure Button\n", ret);
        return;
    }

    while (1) {
        int val = gpio_pin_get_dt(&button);  // read button state

        if (val == 0) {   // pressed (active low)
            gpio_pin_set_dt(&led, 1);  // LED ON
        } else {
            gpio_pin_set_dt(&led, 0);  // LED OFF
        }

        k_msleep(DEBOUNCE_DELAY_MS); // debounce
    }
}
