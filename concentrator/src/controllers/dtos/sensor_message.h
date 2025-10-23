#ifndef SENSOR_MESSAGE_H
#define SENSOR_MESSAGE_H

#include <stdbool.h>
#include <sensor.h>

#define SENSOR_MESSAGE_TYPE_SIZE    25
#define SENSOR_MESSAGE_DATE_SIZE    30

#define SENSOR_MESSAGE_DATE_FORMAT  "%d/%m/%Y %H:%M:%S"

#define SENSOR_MESSAGE_AMOUNT       3

typedef struct
{
    char type [SENSOR_MESSAGE_TYPE_SIZE + 1];
    double value;
    char date [SENSOR_MESSAGE_DATE_SIZE + 1];
} sensor_message_t;

bool sensor_message_create (sensor_message_t *object, const char *type, double value, const char *date);
void sensor_message_print (sensor_message_t *object);
bool sensor_message_from_entity (sensor_message_t *object, sensor_t *sensor);
bool sensor_message_to_entity (sensor_message_t *object, sensor_t *sensor);
bool sensor_message_list_from_entity_list (sensor_message_t object [SENSOR_MESSAGE_AMOUNT], sensor_t sensors [SENSOR_MESSAGE_AMOUNT]);

#endif /* SENSOR_MESSAGE_H */
