#include "simulated_sensor.h"
#include <errno.h>

int simulated_sensor_read(struct sensor_data *data)
{
    if (data == NULL) {
        return -EINVAL;
    }

    /* Repeat the scenario every 30 measurements */
    uint32_t step = data->sequence % 30U;

    /* Air temperature */
    data->temperature = 24.0 - 0.1 * step;

    /* Gradually increasing relative humidity */
    data->humidity = 65.0 + step;

    /* Cooling surface */
    data->surface_temperature = 22.0 - 0.15 * step;

    /* Simulated wetness */
    data->wetness_detected = (step >= 20U);
    data->wetness_raw = data->wetness_detected ? 2800 : 500;

    /* Measurement validity */
    data->air_valid = true;
    data->surface_valid = true;
    data->wetness_valid = true;

    return 0;
}