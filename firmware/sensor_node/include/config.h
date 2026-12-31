#ifndef APP_CONFIG_H
#define APP_CONFIG_H

/* Sensor sampling */
#define SENSOR_INTERVAL_SECONDS 10

/* Sensor error values */
#define DHT_ERROR_VALUE -1000.0

/* Condensation risk thresholds (Celsius) */
#define CONDENSATION_WARNING_MARGIN 2.0
#define CONDENSATION_CRITICAL_MARGIN 0.0

/* Fan PWM duty cycle (%) */
#define FAN_DUTY_NORMAL 0
#define FAN_DUTY_WARNING 50
#define FAN_DUTY_CRITICAL 100
#define FAN_DUTY_UNKNOWN 25

/* Fan control hysteresis (Celsius) */
#define FAN_WARNING_EXIT_MARGIN 3.0
#define FAN_CRITICAL_EXIT_MARGIN 1.0

#endif