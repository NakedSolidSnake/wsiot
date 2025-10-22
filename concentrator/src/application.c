#include <application.h>
#include <string.h>

static bool concentrator_controller_udp_open (concentrator_t *object, concentrator_args_t *args);
static bool concentrator_controller_web_open (concentrator_t *object, concentrator_args_t *args);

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
        do
        {
            if (concentrator_controller_udp_open (object, args) == false)
            {
                sat_status_set (&status, false, "concentrator udp open error");
                break;
            }

            if (concentrator_controller_web_open (object, args) == false)
            {
                sat_status_set (&status, false, "concentrator web open error");
                break;
            }

            sat_status_set (&status, true, "");
        } while (false);
    }

    return status;
}

sat_status_t concentrator_run (concentrator_t *object)
{
    sat_status_t status = sat_status_set (&status, false, "concentrator run error");

    if (object != NULL)
    {
        // if (udp_controller_run (&object->udp) == false &&
        if (web_controller_run (&object->web) == false)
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
        if (udp_controller_close (&object->udp) == true &&
            web_controller_close (&object->web) == true)
        {
            sat_status_set (&status, true, "");
        }
    }

    return status;
}

static bool concentrator_controller_udp_open (concentrator_t *object, concentrator_args_t *args)
{
    udp_controller_args_t udp_args = 
    {
        .port        = args->udp.port,
        .buffer      = args->udp.buffer,
        .buffer_size = args->udp.buffer_size
    };

    return udp_controller_open (&object->udp, &udp_args);
}

static bool concentrator_controller_web_open (concentrator_t *object, concentrator_args_t *args)
{
    web_controller_args_t web_args = 
    {
        .port          = args->web.port,
        .assets_folder = args->web.assets_folder
    };

    return web_controller_open (&object->web, &web_args);
}
