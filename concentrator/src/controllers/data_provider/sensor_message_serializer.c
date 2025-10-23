#include <sensor_message_serializer.h>
#include <sat.h>
#include <string.h>

#define JSON_BUFFER_SIZE  1024

bool sensor_message_list_serializer (sensor_message_t object[SENSOR_MESSAGE_AMOUNT], char *const buffer, uint32_t size)
{
    bool status = false;

    if (object != NULL && buffer != NULL && size > 0)
    {
        sat_json_t array;

        char array_buffer [JSON_BUFFER_SIZE + 1] = {0};

        sat_json_init (&array);
        sat_json_open (&array, &(sat_json_args_t){.buffer = array_buffer, .size = JSON_BUFFER_SIZE});

        sat_json_serialize_create_array (&array);

        for (unsigned int i = 0; i < SENSOR_MESSAGE_AMOUNT; i ++)
        {
            char object_buffer [128 + 1] = {0};

            sat_json_t jobject;

            sat_json_init (&jobject);

            sat_json_open (&jobject, &(sat_json_args_t){.buffer = object_buffer, .size = sizeof(object_buffer)});

            sat_json_serialize_create_object (&jobject);

            sat_json_serialize_add (&jobject, sat_json_type_string, "type", object [i].type);
            sat_json_serialize_add (&jobject, sat_json_type_double, "value", &object [i].value);
            sat_json_serialize_add (&jobject, sat_json_type_string, "date", object [i].date);

            sat_json_serialize_add (&array, sat_json_type_object, "", jobject.json);
        }

        sat_json_string_to_buffer (&array, buffer, size);

        sat_json_close (&array);

        status = true;
    }

    return status;
}