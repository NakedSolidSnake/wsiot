#ifndef UDP_CONTROLLER_H
#define UDP_CONTROLLER_H

#include <sat.h>
#include <service.h>

typedef struct 
{
    sat_udp_t udp;
} udp_controller_t;

typedef struct 
{
    char *port;
    char *buffer;
    uint16_t buffer_size;
    service_t *service;
} udp_controller_args_t;

bool udp_controller_open (udp_controller_t *object, udp_controller_args_t *args);
bool udp_controller_run (udp_controller_t *object);
bool udp_controller_close (udp_controller_t *object);

#endif /* UDP_CONTROLLER_H */
