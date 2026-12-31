#include "alert_logic.h"

struct alert_result evaluate_alert(
    const struct sensor_data *data)
{
    (void)data;

    struct alert_result result = {
        .level = ALERT_UNKNOWN,
        .assessment_complete = false
    };

    return result;
}