#ifndef SENSOR_DATA_H
#define SENSOR_DATA_H

#include <zephyr/kernel.h>
#include <stdbool.h>
#include <stdint.h>

struct sensor_data {
    /* Node identification */
    uint8_t node_id;
    uint32_t sequence;
    bool simulated;

    /* Air measurements */
    double temperature;
    double humidity;

    /* Surface measurements */
    double surface_temperature;

    /* Wetness measurements */
    int wetness_raw;
    bool wetness_detected;

    /* Measurement validity */
    bool air_valid;
    bool surface_valid;
    bool wetness_valid;
};

extern struct k_msgq sensor_queue;

#endif