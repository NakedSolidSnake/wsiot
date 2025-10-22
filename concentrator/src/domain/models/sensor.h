#ifndef SENSOR_H
#define SENSOR_H

#include <time.h>
#include <sensor_type.h>


typedef struct 
{
    sensor_type_t type;
    double value;
    time_t epoch;
} sensor_t;

bool sensor_create (sensor_t *object, sensor_type_t type, double value, time_t epoch);
void sensor_print (sensor_t *object);

#endif /* SENSOR_H */