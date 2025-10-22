#ifndef WEB_CONTROLLER_H
#define WEB_CONTROLLER_H

#include <sat.h>
#include <service.h>

typedef struct 
{
    sat_webserver_t web;
    service_t *service;
} web_controller_t;

typedef struct 
{
    char *port;
    char *assets_folder;
    service_t *service;
} web_controller_args_t;

bool web_controller_open (web_controller_t *object, web_controller_args_t *args);
bool web_controller_run (web_controller_t *object);
bool web_controller_close (web_controller_t *object);

#endif /* WEB_CONTROLLER_H */
