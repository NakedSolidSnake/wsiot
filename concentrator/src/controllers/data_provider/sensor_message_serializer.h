#ifndef SENSOR_MESSAGE_SERIALIZER_H
#define SENSOR_MESSAGE_SERIALIZER_H

#include <sensor_message.h>
#include <stdint.h>

bool sensor_message_list_serializer (sensor_message_t object[SENSOR_MESSAGE_AMOUNT], char *const buffer, uint32_t size);

#endif/* SENSOR_MESSAGE_SERIALIZER_H */