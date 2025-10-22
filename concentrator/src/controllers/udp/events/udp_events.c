#include <udp_events.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sensor_message_deserializer.h>

void events_on_receive (char *buffer, uint32_t *size, void *data)
{
    (void)data;
    (void)size;
    
    sensor_message_t message;

    sensor_message_deserializer (&message, buffer);
    sensor_message_print (&message);
}

void events_on_send (char *buffer, uint32_t *size, void *data)
{
    (void)data;

    char *hello_message = "Hi, from server\n";
    strncpy (buffer, hello_message, strlen (hello_message));
    *size = strlen (hello_message);
}