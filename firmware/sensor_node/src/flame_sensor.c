
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <errno.h>

#include "flame_sensor.h"

#define FLAME_NODE DT_PATH(zephyr_user)

static const struct gpio_dt_spec flame_gpio =
    GPIO_DT_SPEC_GET(FLAME_NODE, flame_gpios);

int flame_init(void)
{
    if (!gpio_is_ready_dt(&flame_gpio)) {
        return -ENODEV;
    }

    return gpio_pin_configure_dt(&flame_gpio, GPIO_INPUT);
}

int flame_read(int *flame_detected)
{
    int value = gpio_pin_get_dt(&flame_gpio);

    if (value < 0) {
        return value;
    }

    *flame_detected = value;

    return 0;
}
