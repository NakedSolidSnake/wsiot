#include <web_controller.h>
#include <web_handlers.h>
#include <assert.h>
#include <unistd.h>

static void web_controller_handlers_register (web_controller_t *object);

bool web_controller_open (web_controller_t *object, web_controller_args_t *args)
{
    bool status = false;

    if (object != NULL && args != NULL)
    {
        sat_status_t __status;

        do
        {
            __status = sat_webserver_init (&object->web);
            if (sat_status_get_result (&__status) == false)
            {
                break;
            }

            sat_webserver_args_t web_args = 
            {
                .endpoint_amount = 1,
                .folder = args->assets_folder,
                .port = args->port,
                .threads_amount = "1",
                .mode = sat_webserver_mode_dynamic,
            };

            __status = sat_webserver_open (&object->web, &web_args);
            if (sat_status_get_result (&__status) == false)
            {
                break;
            }

            object->service = args->service;

            web_controller_handlers_register (object);

            status = true;

        } while (false);
    }

    return status;
}

bool web_controller_run (web_controller_t *object)
{
    while (true)
    {
        sat_webserver_run (&object->web);
        usleep (100);
    }

    return false;
}

bool web_controller_close (web_controller_t *object)
{
    sat_status_t status = sat_webserver_close (&object->web);
    return sat_status_get_result (&status);
}

static void web_controller_handlers_register (web_controller_t *object)
{
    sat_status_t status = sat_webserver_add_endpoint (&object->web, "/", "GET", handlers_index, object->service);
    assert (sat_status_get_result (&status) == true);

    status = sat_webserver_add_endpoint (&object->web, "/v1/sensors", "GET", handlers_sensors_get, object->service);
    assert (sat_status_get_result (&status) == true);
}