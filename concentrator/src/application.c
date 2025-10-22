#include <application.h>
#include <string.h>

sat_status_t concentrator_init (concentrator_t *object)
{
    sat_status_t status = sat_status_set (&status, false, "concentrator init error");

    if (object != NULL)
    {

        memset (object, 0, sizeof (concentrator_t));

        sat_status_set (&status, true, "");
    }

    return status;
}

sat_status_t concentrator_open (concentrator_t *object, concentrator_args_t *args)
{
    sat_status_t status = sat_status_set (&status, false, "concentrator open error");

    if (object != NULL && args != NULL)
    {
        udp_controller_args_t udp_args = 
        {
            .port        = args->udp.port,
            .buffer      = args->udp.buffer,
            .buffer_size = args->udp.buffer_size
        };

        if (udp_controller_open (&object->udp, &udp_args) == true)
        {
            sat_status_set (&status, true, "");
        }
    }

    return status;
}

sat_status_t concentrator_run (concentrator_t *object)
{
    sat_status_t status = sat_status_set (&status, false, "concentrator run error");

    if (object != NULL)
    {
        if (udp_controller_run (&object->udp) == false)
        {
            sat_status_set (&status, false, "concentrator run stopped");
        }
    }

    return status;
}

sat_status_t concentrator_close (concentrator_t *object)
{
    sat_status_t status = sat_status_set (&status, false, "concentrator close error");

    if (object != NULL)
    {
        if (udp_controller_close (&object->udp) == true)
        {
            sat_status_set (&status, true, "");
        }
    }

    return status;
}
