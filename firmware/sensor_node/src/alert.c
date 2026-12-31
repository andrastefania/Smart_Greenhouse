#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include "sensor_data.h"
#include "alert_logic.h"
#include "config.h"

void alert_thread(void)
{
    struct sensor_data data;

    while (1) {
        if (k_msgq_get(&sensor_queue, &data, K_FOREVER) != 0) {
            continue;
        }

        bool dht_ok =
            (data.temperature != DHT_ERROR_VALUE) &&
            (data.humidity != DHT_ERROR_VALUE);

        struct alert_result result = evaluate_alert(&data);

        const char *status;

        switch (result.level) {
        case ALERT_NORMAL:
            status = "NORMAL";
            break;
        case ALERT_WARNING:
            status = "WARNING";
            break;
        case ALERT_CRITICAL:
            status = "CRITICAL";
            break;
        default:
            status = "UNKNOWN";
            break;
        }

        if (dht_ok) {
            printk("T: %.2f C | RH: %.2f %% | S: %s\n",
                   data.temperature,
                   data.humidity,
                   status);
        } else {
            printk("T: N/A | RH: N/A | S: %s\n", status);
        }
    }
}

K_THREAD_DEFINE(alert_tid, 2048, alert_thread,
                NULL, NULL, NULL, 5, 0, 0);