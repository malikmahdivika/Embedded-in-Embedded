/*
 * main.c
 */

#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

/* 1000 msec = 1 sec */
#define SLEEP_TIME_MS   1000

/* The devicetree node identifier for the "led0" alias. */
#define LED0_NODE DT_ALIAS(led0)
#define LED1_NODE DT_ALIAS(led1)
#define LED2_NODE DT_ALIAS(led2)
#define LED3_NODE DT_ALIAS(led3)

/*
 * A build error on this line means your board is unsupported.
 * See the sample documentation for information on how to fix this.
 */

static const struct gpio_dt_spec led0 = GPIO_DT_SPEC_GET(LED0_NODE, gpios);
static const struct gpio_dt_spec led1 = GPIO_DT_SPEC_GET(LED1_NODE, gpios);
static const struct gpio_dt_spec led2 = GPIO_DT_SPEC_GET(LED2_NODE, gpios);
static const struct gpio_dt_spec led3 = GPIO_DT_SPEC_GET(LED3_NODE, gpios);
static const struct gpio_dt_spec LEDs[4] = {led0, led1, led2, led3};

int main(void)
{
    for (int i = 0; i < 4; i++) {
        if (!gpio_is_ready_dt(&LEDs[i])) {
            return 0;
        }
    }
    /*
    if (!gpio_is_ready_dt(&led0) || !gpio_is_ready_dt(&led1) || 
        !gpio_is_ready_dt(&led2) || !gpio_is_ready_dt(&led3)) {
        return 0;
    }*/

    int ret0 = gpio_pin_configure_dt(&led0, GPIO_OUTPUT_ACTIVE);
    int ret1 = gpio_pin_configure_dt(&led1, GPIO_OUTPUT_ACTIVE);
    int ret2 = gpio_pin_configure_dt(&led2, GPIO_OUTPUT_ACTIVE);
    int ret3 = gpio_pin_configure_dt(&led3, GPIO_OUTPUT_ACTIVE);
    if (ret0 < 0 || ret1 < 0 || ret2 < 0 || ret3 < 0) {
        return 0;
    }

    while (1) {
        gpio_pin_toggle_dt(&led0);
        gpio_pin_toggle_dt(&led1);
        gpio_pin_toggle_dt(&led2);
        gpio_pin_toggle_dt(&led3);

        k_msleep(SLEEP_TIME_MS);
    }

    return 0;
}
