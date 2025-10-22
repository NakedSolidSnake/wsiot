#include <sensor_type.h>
#include <stdint.h>
#include <string.h>

#define SENSOR_TYPE_AMOUNT       3
#define SENSOR_TYPE_TEMPERATURE  "temperature"
#define SENSOR_TYPE_HUMIDITY     "humidity"
#define SENSOR_TYPE_BAROMETRY    "barometry"
#define SENSOR_TYPE_UNDEFINED    "undefined"

typedef struct 
{
    const char *const string;
    sensor_type_t type;
} sensor_type_pair_t;

typedef struct 
{
    sensor_type_pair_t types [SENSOR_TYPE_AMOUNT];
    uint8_t amount;
} sensor_type_map_t;

static sensor_type_map_t map = 
{
    .types = 
    {
        {.string = SENSOR_TYPE_TEMPERATURE, .type = sensor_type_temperature},
        {.string = SENSOR_TYPE_HUMIDITY,    .type = sensor_type_humidity},
        {.string = SENSOR_TYPE_BAROMETRY,   .type = sensor_type_barometry},
    },
    .amount = SENSOR_TYPE_AMOUNT
};

bool sensor_type_is_valid (sensor_type_t type)
{
    bool status = false;
    
    if (type >= sensor_type_temperature && type <= sensor_type_barometry)
    {
        status = true;
    }

    return status;
}

sensor_type_t sensor_type_get_from_string (const char *const type_string)
{
    sensor_type_t type = sensor_type_undefined;

    for (uint8_t i = 0; i < map.amount && type_string != NULL; i++)
    {
        if (strcmp (map.types [i].string, type_string) == 0)
        {
            type = map.types [i].type;

            break;
        }
    }

    return type;
}

const char *const sensor_type_get_string (sensor_type_t type)
{
    const char *type_string = SENSOR_TYPE_UNDEFINED;

    for (uint8_t i = 0; i < map.amount; i++)
    {

        if (map.types [i].type == type)
        {
            type_string = map.types [i].string;

            break;
        }
    }

    return type_string;
}