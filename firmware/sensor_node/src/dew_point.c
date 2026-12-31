#include "dew_point.h"

#include <math.h>
#include <errno.h>
#include <stddef.h>

#define MAGNUS_A 17.625
#define MAGNUS_B 243.04

int dew_point_calculate(
    double temperature,
    double humidity,
    double *dew_point)
{
    if (dew_point == NULL) {
        return -EINVAL;
    }

    /* Validate input values */
    if (!isfinite(temperature) || !isfinite(humidity)) {
        return -EINVAL;
    }

    if (temperature < -40.0 || temperature > 50.0 ||
        humidity <= 0.0 || humidity > 100.0) {
        return -ERANGE;
    }

    /* Magnus approximation */
    double gamma =
        log(humidity / 100.0) +
        (MAGNUS_A * temperature) /
        (MAGNUS_B + temperature);

    double result =
        (MAGNUS_B * gamma) /
        (MAGNUS_A - gamma);

    if (!isfinite(result) || result < -40.0 ||
        result > 50.0) {
        return -ERANGE;
    }

    *dew_point = result;

    return 0;
}