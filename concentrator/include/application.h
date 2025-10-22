#ifndef APPLICATION_H_
#define APPLICATION_H_

#include <sat.h>

typedef struct
{
    int dummy; // your context
} concentrator_t;

typedef struct 
{
    int dummy;
} concentrator_args_t;

sat_status_t concentrator_init (concentrator_t *object);
sat_status_t concentrator_open (concentrator_t *object, concentrator_args_t *args);
sat_status_t concentrator_run (concentrator_t *object);
sat_status_t concentrator_close (concentrator_t *object);

#endif/* APPLICATION_H_ */