#include <application.h>
#include <string.h>

static bool concentrator_controller_udp_open (concentrator_t *object);
static bool concentrator_controller_web_open (concentrator_t *object);

static void *concentrator_udp_run (void *args);
static void *concentrator_web_run (void *args);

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
            config_load (&object->config, args->config_file);

            if (service_open (&object->service, &(service_args_t){.path = object->config.csv_path}) == false)
            {
                sat_status_set (&status, false, "concentrator service open error");
                break;
            }

            if (concentrator_controller_udp_open (object) == false)
            {
                sat_status_set (&status, false, "concentrator udp open error");
                break;
            }

            if (concentrator_controller_web_open (object) == false)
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
    sat_status_t status = sat_status_set (&status, true, "");

    if (object != NULL)
    {
        pthread_t udp_thread;
        pthread_t web_thread;

        pthread_create (&udp_thread, NULL, concentrator_udp_run, &object->udp);
        pthread_create (&web_thread, NULL, concentrator_web_run, &object->web);

        pthread_join (udp_thread, NULL);
        pthread_join (web_thread, NULL);
    }

    return status;
}

sat_status_t concentrator_close (concentrator_t *object)
{
    sat_status_t status = sat_status_set (&status, false, "concentrator close error");

    if (object != NULL)
    {
        if (udp_controller_close (&object->udp) == true &&
            web_controller_close (&object->web) == true &&
            service_close (&object->service) == true)
        {
            config_unload (&object->config);
            sat_status_set (&status, true, "");
        }
    }

    return status;
}

static bool concentrator_controller_udp_open (concentrator_t *object)
{
    udp_controller_args_t udp_args = 
    {
        .port        = object->config.udp.port,
        .buffer      = object->config.udp.buffer.data,
        .buffer_size = object->config.udp.buffer.size,
        .service     = &object->service
    };

    return udp_controller_open (&object->udp, &udp_args);
}

static bool concentrator_controller_web_open (concentrator_t *object)
{
    web_controller_args_t web_args = 
    {
        .port          = object->config.web.port,
        .assets_folder = object->config.web.assets_folder,
        .service       = &object->service
    };

    return web_controller_open (&object->web, &web_args);
}

static void *concentrator_udp_run (void *args)
{
    udp_controller_t *udp = (udp_controller_t *)args;
    udp_controller_run (udp);
    return NULL;
}

static void *concentrator_web_run (void *args)
{
    web_controller_t *web = (web_controller_t *)args;
    web_controller_run (web);
    return NULL;
}