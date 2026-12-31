#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include "sensor_data.h"
#include "alert_logic.h"

void processing_thread(void)
{
    struct sensor_data data;

    while (1) {
        if (k_msgq_get(&sensor_queue, &data, K_FOREVER) != 0) {
            continue;
        }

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

        /* Node identification */
        printk("NODE:%u | SEQ:%u | MODE:%s | ",
               (unsigned int)data.node_id,
               (unsigned int)data.sequence,
               data.simulated ? "SIMULATED" : "REAL");

        /* Air temperature and humidity */
        if (data.air_valid) {
            printk("T:%.2f C | RH:%.2f %% | ",
                   data.temperature,
                   data.humidity);
        } else {
            printk("T:N/A | RH:N/A | ");
        }

        /* Surface temperature */
        if (data.surface_valid) {
            printk("Ts:%.2f C | ",
                   data.surface_temperature);
        } else {
            printk("Ts:N/A | ");
        }

        /* Wetness */
        if (data.wetness_valid) {
            printk("WET:%s | RAW:%d | ",
                   data.wetness_detected ? "YES" : "NO",
                   data.wetness_raw);
        } else {
            printk("WET:N/A | RAW:N/A | ");
        }

        /* Calculated dew point */
        if (result.dew_point_valid) {
            printk("Td:%.2f C | ", result.dew_point);
        } else {
            printk("Td:N/A | ");
        }

        /* Condensation margin */
        if (result.margin_valid) {
            printk("DT:%.2f C | ", result.condensation_margin);
        } else {
            printk("DT:N/A | ");
        }

        /* Assessment completeness */
        printk("COMPLETE:%s | ",
            result.assessment_complete ? "YES" : "NO");

        /* Risk status */
        printk("S:%s\n", status);
            }
        }

K_THREAD_DEFINE(alert_tid, 2048, processing_thread,
                NULL, NULL, NULL, 5, 0, 0);