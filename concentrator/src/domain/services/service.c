#include <service.h>
#include <string.h>
#include <stdio.h>

bool service_open (service_t *object, service_args_t *args)
{
    bool status = false;

    if (object != NULL && args != NULL)
    {
        if (repository_open (&object->repository) == true &&
            repository_csv_open (&object->csv, &(repository_csv_args_t){.path = args->path}) == true)
        {
            status = true;
        }
    }

    return status;
}

bool service_sensor_update_by (service_t *object, sensor_t *sensor)
{
    bool status = false;

    if (object != NULL && sensor != NULL)
    {
        if (repository_sensor_update_by (&object->repository, sensor) == true)
        {
            repository_csv_append (&object->csv, sensor);
            status = true;
        }
    }

    return status;
}

bool service_sensor_get_by_type (service_t *object, sensor_type_t type, sensor_t *sensor)
{
    bool status = false;

    if (object != NULL && sensor != NULL)
    {
        status = repository_sensor_get_by_type (&object->repository, type, sensor);
    }

    return status;
}

bool service_sensor_get_all (service_t *object, sensor_t sensors [SERVICE_SENSOR_AMOUNT])
{
    bool status = false;

    if (object != NULL && sensors != NULL)
    {
        status = repository_sensor_get_all (&object->repository, sensors);
    }

    return status;
}

bool service_close (service_t *object)
{
    bool status = false;

    if (object != NULL)
    {
        status = repository_close (&object->repository);
    }

    return status;
}