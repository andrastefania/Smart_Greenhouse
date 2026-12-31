#include "alert_logic.h"
#include "dew_point.h"
#include "config.h"

#include <math.h>

struct alert_result evaluate_alert(
    const struct sensor_data *data)
{
    struct alert_result result = {
        .level = ALERT_UNKNOWN
    };

    if (data == NULL) {
        return result;
    }

    /* Calculate dew point */
    if (data->air_valid) {
        result.dew_point_valid =
            (dew_point_calculate(
                data->temperature,
                data->humidity,
                &result.dew_point) == 0);
    }

    /* Calculate condensation margin */
    if (result.dew_point_valid &&
        data->surface_valid &&
        isfinite(data->surface_temperature)) {

        result.condensation_margin =
            data->surface_temperature - result.dew_point;

        result.margin_valid = true;
    }

    /* Check assessment completeness */
    result.assessment_complete =
        result.margin_valid && data->wetness_valid;

    /* Detected wetness has priority */
    if (data->wetness_valid && data->wetness_detected) {
        result.level = ALERT_CRITICAL;
    }
    else if (result.margin_valid) {

        if (result.condensation_margin <=
            CONDENSATION_CRITICAL_MARGIN) {

            result.level = ALERT_CRITICAL;
        }
        else if (result.condensation_margin <=
                 CONDENSATION_WARNING_MARGIN) {

            result.level = ALERT_WARNING;
        }
        else if (result.assessment_complete) {

            result.level = ALERT_NORMAL;
        }
    }

    return result;
}