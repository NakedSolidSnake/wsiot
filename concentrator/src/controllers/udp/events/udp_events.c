#include <udp_events.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void events_on_receive (char *buffer, uint32_t *size, void *data)
{
    (void)size;
    (void)data;
    if (strcmp (buffer, "exit") == 0)
        exit (0);

    printf ("Server: %s", buffer);
}

void events_on_send (char *buffer, uint32_t *size, void *data)
{
    (void)data;

    char *hello_message = "Hi, from server\n";
    strncpy (buffer, hello_message, strlen (hello_message));
    *size = strlen (hello_message);
}