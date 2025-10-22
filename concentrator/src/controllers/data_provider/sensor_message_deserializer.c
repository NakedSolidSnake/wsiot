#include <sensor_message_deserializer.h>
#include <sat.h>
#include <string.h>

bool sensor_message_deserializer (sensor_message_t *object, const char *buffer)
{
    static bool first_call = false;
    static sat_json_t json;

    if (first_call == false)
    {
        sat_json_init (&json);
        
        first_call = true;
    }

    const sat_json_mapper_t mapper [] =
    {
        { .token = "type",  .data = object->type,   .type = sat_json_type_string, .size = sizeof (object->type) },
        { .token = "value", .data = &object->value, .type = sat_json_type_double, .size = sizeof (double) },
        { .token = "date",  .data = object->date,   .type = sat_json_type_string, .size = sizeof (object->date) }
    };

    sat_status_t status = sat_json_deserialize (&json, buffer, (sat_json_mapper_t *)mapper, 3);

    return sat_status_get_result (&status);
}