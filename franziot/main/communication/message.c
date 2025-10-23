#include "message.h"
#include "definitions.h"
#include <string.h>
#include <stdio.h>
#include <time.h>

#define MESSAGE_DATE_SIZE       30
#define MESSAGE_DATE_FORMAT     "%d/%m/%Y %H:%M:%S"

bool message_format (message_t *object, char *sensor, float value)
{
    bool status = false;

    if (object != NULL && sensor != NULL)
    {
        char datetime [MESSAGE_DATE_SIZE + 1];

        time_t now = time (NULL);
        struct tm *info = localtime (&now);

        strftime (datetime, MESSAGE_DATE_SIZE, MESSAGE_DATE_FORMAT, info);

        snprintf (object->buffer, MESSAGE_BUFFER_SIZE, FORMAT, sensor, value, datetime);

        status = true;
    }

    return status;
}