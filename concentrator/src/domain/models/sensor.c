#include <sensor.h>
#include <stdio.h>
#include <string.h>

bool sensor_create (sensor_t *object, sensor_type_t type, double value, time_t epoch)
{
    bool status = false;

    if (object != NULL && sensor_type_is_valid (type) == true)
    {
        memset (object, 0, sizeof (sensor_t));

        object->type = type;
        object->value = value;
        object->epoch = epoch;

        status = true;
    }

    return status;
}

void sensor_print (sensor_t *object)
{
    printf ("Type: %d, Value: %.2lf, Date: %ld\n", object->type, object->value, object->epoch);
}