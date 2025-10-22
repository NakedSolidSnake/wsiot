#ifndef APPLICATION_H_
#define APPLICATION_H_

#include <udp_controller.h>

typedef struct
{
    udp_controller_t udp;
    char *buffer;
    uint16_t buffer_size;
} concentrator_t;

typedef struct 
{
    /* Parâmetros para configurar o servidor UDP */
    struct 
    {
        char *port;
        char *buffer;
        uint16_t buffer_size;
    } udp;
} concentrator_args_t;

sat_status_t concentrator_init (concentrator_t *object);
sat_status_t concentrator_open (concentrator_t *object, concentrator_args_t *args);
sat_status_t concentrator_run (concentrator_t *object);
sat_status_t concentrator_close (concentrator_t *object);

#endif/* APPLICATION_H_ */