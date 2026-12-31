#include <zephyr/kernel.h>

#include "sensor_data.h"
#include "dht11_sensor.h"
#include "simulated_sensor.h"
#include "config.h"

K_MSGQ_DEFINE(sensor_queue, sizeof(struct sensor_data), 10, 4);

void sensor_thread(void)
{
    uint32_t sequence = 0U;

    while (1) {
        struct sensor_data data = {
            .node_id = APP_NODE_ID,
            .sequence = sequence++,
            .simulated = (APP_SIMULATED != 0),
            .temperature = DHT_ERROR_VALUE,
            .humidity = DHT_ERROR_VALUE
        };

#if APP_SIMULATED

        if (simulated_sensor_read(&data) != 0) {
            printk("ERROR: Simulated sensor acquisition failed\n");
        }

#else

        if (dht11_read(&data) == 0) {
            data.air_valid = true;
        } else {
            data.temperature = DHT_ERROR_VALUE;
            data.humidity = DHT_ERROR_VALUE;
        }

#endif

        if (k_msgq_put(&sensor_queue, &data, K_NO_WAIT) != 0) {
            printk("WARNING: Sensor queue full\n");
        }

        k_sleep(K_SECONDS(SENSOR_INTERVAL_SECONDS));
    }
}

K_THREAD_DEFINE(sensor_tid, 2048, sensor_thread,
                NULL, NULL, NULL, 5, 0, 0);