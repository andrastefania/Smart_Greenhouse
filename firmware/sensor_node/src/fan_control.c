#include "fan_control.h"
#include "config.h"

#include <stddef.h>

uint8_t fan_control_update(
    const struct alert_result *result,
    uint8_t previous_duty)
{
    /* Missing or insufficient data */
    if (result == NULL || result->level == ALERT_UNKNOWN) {
        return previous_duty == FAN_DUTY_CRITICAL
            ? FAN_DUTY_CRITICAL
            : FAN_DUTY_UNKNOWN;
    }

    /* Critical risk requires maximum ventilation */
    if (result->level == ALERT_CRITICAL) {
        return FAN_DUTY_CRITICAL;
    }

    /* Critical state hysteresis */
    if (previous_duty == FAN_DUTY_CRITICAL) {
        if (!result->assessment_complete ||
            !result->margin_valid ||
            result->condensation_margin <=
                FAN_CRITICAL_EXIT_MARGIN) {

            return FAN_DUTY_CRITICAL;
        }
    }

    /* Preventive ventilation */
    if (result->level == ALERT_WARNING) {
        return FAN_DUTY_WARNING;
    }

    /* Warning state hysteresis */
    if (result->level == ALERT_NORMAL) {
        if (previous_duty >= FAN_DUTY_WARNING &&
            result->margin_valid &&
            result->condensation_margin <=
                FAN_WARNING_EXIT_MARGIN) {

            return FAN_DUTY_WARNING;
        }

        return FAN_DUTY_NORMAL;
    }

    return FAN_DUTY_UNKNOWN;
}