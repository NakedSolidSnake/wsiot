#include <udp_events.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sensor_message_deserializer.h>
#include <sensor.h>
#include <service.h>

void events_on_receive (char *buffer, uint32_t *size, void *data)
{
    service_t *service = (service_t *)data;

    (void)size;
    
    sensor_message_t message;
    sensor_t sensor;

    sensor_message_deserializer (&message, buffer);
    sensor_message_to_entity (&message, &sensor);

    service_sensor_update_by (service, &sensor);
}

void events_on_send (char *buffer, uint32_t *size, void *data)
{
    (void)data;

    char *hello_message = "Hi, from server\n";
    strncpy (buffer, hello_message, strlen (hello_message));
    *size = strlen (hello_message);
}