#ifndef SENSOR_TYPE_H_
#define SENSOR_TYPE_H_

#include <stdbool.h>

typedef enum 
{
    sensor_type_temperature = 1,
    sensor_type_humidity,
    sensor_type_barometry,
    sensor_type_undefined = 99

} sensor_type_t;

bool sensor_type_is_valid (sensor_type_t type);
sensor_type_t sensor_type_get_from_string (const char *const type_string);
const char *const sensor_type_get_string (sensor_type_t type);

#endif 