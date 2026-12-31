#include <zephyr/kernel.h>

#include "sensor_data.h"
#include "dht11_sensor.h"
#include "config.h"

K_MSGQ_DEFINE(sensor_queue, sizeof(struct sensor_data), 10, 4);

void sensor_thread(void)
{
    struct sensor_data data ={0};

    while (1) {
        data.temperature = DHT_ERROR_VALUE;
        data.humidity = DHT_ERROR_VALUE;

        if (dht11_read(&data) != 0) {
            data.temperature = DHT_ERROR_VALUE;
            data.humidity = DHT_ERROR_VALUE;
        }

        if (k_msgq_put(&sensor_queue, &data, K_NO_WAIT) != 0) {
            printk("WARNING: Sensor queue full\n");
        }

        k_sleep(K_SECONDS(SENSOR_INTERVAL_SECONDS));
    }
}

K_THREAD_DEFINE(sensor_tid, 2048, sensor_thread,
                NULL, NULL, NULL, 5, 0, 0);