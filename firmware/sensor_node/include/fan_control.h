#ifndef FAN_CONTROL_H
#define FAN_CONTROL_H

#include <stdint.h>
#include "alert_logic.h"

uint8_t fan_control_update(
    const struct alert_result *result,
    uint8_t previous_duty
);

#endif