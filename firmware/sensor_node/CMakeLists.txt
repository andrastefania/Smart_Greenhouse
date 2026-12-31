cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(sensor_node)

# Node-specific configuration
set(APP_NODE_ID 1 CACHE STRING "Sensor node identifier")
option(APP_SIMULATED "Enable simulated sensor measurements" OFF)

target_compile_definitions(app PRIVATE
    APP_NODE_ID=${APP_NODE_ID}
    APP_SIMULATED=$<BOOL:${APP_SIMULATED}>
)

target_include_directories(app PRIVATE include)

target_sources(app PRIVATE
    src/main.c
    src/dht11_sensor.c
    src/sensor_monitor.c
    src/data_processing.c
    src/alert_logic.c
    src/simulated_sensor.c
    src/dew_point.c
    src/fan_control.c
)