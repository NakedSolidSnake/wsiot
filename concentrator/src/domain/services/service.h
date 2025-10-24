#ifndef SERVICE_H
#define SERVICE_H

#include <stdbool.h>
#include <sensor.h>
#include <repository.h>
#include <repository_csv.h>

#define SERVICE_SENSOR_AMOUNT 3

typedef struct 
{
    repository_t repository;
    repository_csv_t csv;
} service_t;

typedef struct 
{
    const char *path;
} service_args_t;

bool service_open (service_t *object, service_args_t *args);
bool service_sensor_update_by (service_t *object, sensor_t *sensor);
bool service_sensor_get_by_type (service_t *object, sensor_type_t type, sensor_t *sensor);
bool service_sensor_get_all (service_t *object, sensor_t sensors [SERVICE_SENSOR_AMOUNT]);
bool service_close (service_t *object);

#endif/* SERVICE_H */