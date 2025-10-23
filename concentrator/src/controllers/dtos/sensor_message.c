#include <sensor_message.h>
#include <string.h>
#include <stdio.h>
#include <sat.h>

bool sensor_message_create (sensor_message_t *object, const char *type, double value, const char *date)
{
    bool status = false;

    if (object != NULL && type != NULL && date != NULL)
    {
        strncpy (object->type, type, SENSOR_MESSAGE_TYPE_SIZE);
        object->value = value;
        strncpy (object->date, date, SENSOR_MESSAGE_DATE_SIZE);

        status = true;
    }

    return status;
}

void sensor_message_print (sensor_message_t *object)
{
    if (object != NULL)
    {
        printf ("Sensor: %s, Value: %.2lf, Date: %s\n", object->type, object->value, object->date);
    }
}

bool sensor_message_from_entity (sensor_message_t *object, sensor_t *sensor)
{
    bool status = false;

    if (object != NULL && sensor != NULL)
    {
        memset (object, 0, sizeof (sensor_message_t));

        strncpy (object->type, sensor_type_get_string (sensor->type), SENSOR_MESSAGE_TYPE_SIZE);
        object->value = sensor->value;
        status = sat_time_get_date_by_epoch (object->date, SENSOR_MESSAGE_DATE_SIZE, SENSOR_MESSAGE_DATE_FORMAT, sensor->epoch);
    }

    return status;
}

bool sensor_message_to_entity (sensor_message_t *object, sensor_t *sensor)
{
    bool status = false;

    do
    {
        if (object == NULL || sensor == NULL)
        {
            break;
        }

        sensor_type_t type = sensor_type_get_from_string (object->type);
        if (sensor_type_is_valid (type) == false)
        {
            break;
        }

        time_t epoch = sat_time_get_epoch_by_string (object->date, SENSOR_MESSAGE_DATE_FORMAT);

        if (sensor_create (sensor, type, object->value, epoch) == false)
        {
            break;
        }

        status = true;

    } while (false);

    return status;
}

bool sensor_message_list_from_entity_list (sensor_message_t object [SENSOR_MESSAGE_AMOUNT], sensor_t sensors [SENSOR_MESSAGE_AMOUNT])
{
    bool status = false;

    if (object != NULL && sensors != NULL)
    {
        memset (object, 0, sizeof (sensor_message_t) * SENSOR_MESSAGE_AMOUNT);
        
        status = true;

        for (int i = 0; i < SENSOR_MESSAGE_AMOUNT; i++)
        {
            if (sensor_message_from_entity (&object[i], &sensors[i]) == false)
            {
                status = false;
                break;
            }
        }
    }

    return status;
}