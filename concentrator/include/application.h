#ifndef APPLICATION_H_
#define APPLICATION_H_

#include <udp_controller.h>
#include <web_controller.h>
#include <service.h>

typedef struct
{
    udp_controller_t udp;
    web_controller_t web;
    char *buffer;
    uint16_t buffer_size;
    service_t service;
} concentrator_t;

typedef struct 
{
    struct 
    {
        char *port;
        char *buffer;
        uint16_t buffer_size;
    } udp;

    /* Configurações para o controlador Web */
    struct 
    {
        char *port;
        char *assets_folder;
    } web;

    const char *path;
} concentrator_args_t;

sat_status_t concentrator_init (concentrator_t *object);
sat_status_t concentrator_open (concentrator_t *object, concentrator_args_t *args);
sat_status_t concentrator_run (concentrator_t *object);
sat_status_t concentrator_close (concentrator_t *object);

#endif/* APPLICATION_H_ */