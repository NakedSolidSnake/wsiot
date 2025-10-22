#ifndef UDP_EVENTS_H
#define UDP_EVENTS_H

#include <stdint.h>

void events_on_receive (char *buffer, uint32_t *size, void *data);
void events_on_send (char *buffer, uint32_t *size, void *data);

#endif /* UDP_EVENTS_H */