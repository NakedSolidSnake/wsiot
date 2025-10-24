#ifndef APPLICATION_H_
#define APPLICATION_H_

#include <udp_controller.h>
#include <web_controller.h>
#include <service.h>
#include <config.h>

typedef struct
{
    udp_controller_t udp;
    web_controller_t web;
    service_t service;
    config_t config;
} concentrator_t;

typedef struct 
{
    const char *config_file;

} concentrator_args_t;

sat_status_t concentrator_init (concentrator_t *object);
sat_status_t concentrator_open (concentrator_t *object, concentrator_args_t *args);
sat_status_t concentrator_run (concentrator_t *object);
sat_status_t concentrator_close (concentrator_t *object);

#endif/* APPLICATION_H_ */