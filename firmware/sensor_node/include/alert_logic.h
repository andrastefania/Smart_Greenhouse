#ifndef ALERT_LOGIC_H
#define ALERT_LOGIC_H

#include <stdbool.h>
#include "sensor_data.h"

enum alert_level {
    ALERT_NORMAL,
    ALERT_WARNING,
    ALERT_CRITICAL,
    ALERT_UNKNOWN
};

struct alert_result {
    enum alert_level level;

    /* Calculated values */
    double dew_point;
    double condensation_margin;

    /* Calculation validity */
    bool dew_point_valid;
    bool margin_valid;

    /* Assessment status */
    bool assessment_complete;
};

struct alert_result evaluate_alert(
    const struct sensor_data *data
);

#endif