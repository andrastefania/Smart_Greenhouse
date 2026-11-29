
cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(sensor_node)

# Node-specific configuration
set(APP_NODE_ID 1 CACHE STRING "Sensor node identifier")
option(APP_FLAME_SENSOR_ENABLED "Enable flame sensor" ON)

target_compile_definitions(app PRIVATE
    APP_NODE_ID=${APP_NODE_ID}
    APP_FLAME_SENSOR_ENABLED=$<BOOL:${APP_FLAME_SENSOR_ENABLED}>
)

target_include_directories(app PRIVATE include)

target_sources(app PRIVATE
    src/main.c
    src/dht11_sensor.c
    src/sensor_monitor.c
    src/alert.c
    src/mq2_sensor.c
    src/flame_sensor.c
    src/alert_logic.c
)
