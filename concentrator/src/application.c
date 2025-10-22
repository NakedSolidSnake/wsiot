#include <application.h>
#include <string.h>

static void on_receive (char *buffer, uint32_t *size, void *data);
static void on_send (char *buffer, uint32_t *size, void *data);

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
        sat_udp_args_t udp_args = 
        {
            .type   = sat_udp_type_server,
            .server = 
            {
                .service = args->udp.port,
                .buffer  = args->udp.buffer,
                .size    = args->udp.buffer_size,
                .type    = sat_udp_server_type_interactive,
                .events  = 
                {
                    .on_receive = on_receive,
                    .on_send = on_send
                }
            }
        };

        status = sat_udp_open (&object->server, &udp_args);
    }

    return status;
}

sat_status_t concentrator_run (concentrator_t *object)
{
    sat_status_t status = sat_status_set (&status, false, "concentrator run error");

    if (object != NULL)
    {
        do
        {
            status = sat_udp_run (&object->server);
        } while (sat_status_get_result (&status) == true);
    }

    return status;
}

sat_status_t concentrator_close (concentrator_t *object)
{
    sat_status_t status = sat_status_set (&status, false, "concentrator close error");

    if (object != NULL)
    {
        status = sat_udp_close (&object->server);
    }

    return status;
}

static void on_receive (char *buffer, uint32_t *size, void *data)
{
    (void)size;
    (void)data;
    if (strcmp (buffer, "exit") == 0)
        exit (0);

    printf ("Server: %s", buffer);
}

static void on_send (char *buffer, uint32_t *size, void *data)
{
    (void)data;

    char *hello_message = "Hi, from server\n";
    strncpy (buffer, hello_message, strlen (hello_message));
    *size = strlen (hello_message);
}