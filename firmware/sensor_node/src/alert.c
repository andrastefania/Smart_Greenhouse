#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <stdio.h>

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

        bool dht_ok = (data.temperature != DHT_ERROR_VALUE);
        bool mq2_ok = (data.mq2_raw != MQ2_ERROR_VALUE);
        bool flame_ok =
            (data.flame_detected == FLAME_NOT_DETECTED ||
             data.flame_detected == FLAME_DETECTED);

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

        /* Build alert reasons */
        char reason[64];
        int pos = 0;

        if (result.extreme_temperature) {
            pos += snprintf(reason + pos, sizeof(reason) - pos,
                            "EXTREME_TEMP");
        } else if (result.high_temperature) {
            pos += snprintf(reason + pos, sizeof(reason) - pos,
                            "HIGH_TEMP");
        }

        if (result.extreme_gas) {
            pos += snprintf(reason + pos, sizeof(reason) - pos,
                            "%sEXTREME_GAS", pos ? "," : "");
        } else if (result.high_gas) {
            pos += snprintf(reason + pos, sizeof(reason) - pos,
                            "%sHIGH_GAS", pos ? "," : "");
        }

        if (result.flame_detected) {
            pos += snprintf(reason + pos, sizeof(reason) - pos,
                            "%sFLAME", pos ? "," : "");
        }

        if (pos == 0) {
            snprintf(reason, sizeof(reason), "NONE");
        }

        /* Format sensor values */
        char temp[20], humidity[20], gas[20], flame[20];

        if (dht_ok) {
            snprintf(temp, sizeof(temp), "%.2f", data.temperature);
            snprintf(humidity, sizeof(humidity), "%.2f", data.humidity);
        } else {
            snprintf(temp, sizeof(temp), "N/A");
            snprintf(humidity, sizeof(humidity), "N/A");
        }

        if (mq2_ok) {
            snprintf(gas, sizeof(gas), "%d", data.mq2_raw);
        } else {
            snprintf(gas, sizeof(gas), "N/A");
        }

        if (flame_ok) {
            snprintf(flame, sizeof(flame), "%d", data.flame_detected);
        } else {
            snprintf(flame, sizeof(flame), "N/A");
        }

        /* Print complete message */
        char message[160];

        snprintf(message, sizeof(message),
                 "🌡️:%s 💧:%s 💨:%s 🔥:%s S:%s R:%s\n",
                 temp, humidity, gas, flame, status, reason);

        printk("%s", message);
    }
}

K_THREAD_DEFINE(alert_tid, 2048, alert_thread,
                NULL, NULL, NULL, 5, 0, 0);
