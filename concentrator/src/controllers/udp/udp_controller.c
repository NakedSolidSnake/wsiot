#include <udp_controller.h>
#include <udp_events.h>

bool udp_controller_open (udp_controller_t *object, udp_controller_args_t *args)
{
    sat_udp_args_t udp_args = 
    {
        .type   = sat_udp_type_server,
        .server = 
        {
            .service = args->port,
            .buffer  = args->buffer,
            .size    = args->buffer_size,
            .type    = sat_udp_server_type_interactive,
            .events  = 
            {
                .on_receive = events_on_receive,
                .on_send = events_on_send
            },
            .data    = args->service
        }
    };

    sat_status_t status = sat_udp_open (&object->udp, &udp_args);

    return sat_status_get_result (&status);
}

bool udp_controller_run (udp_controller_t *object)
{
    sat_status_t status = sat_status_set (&status, false, "udp controller run error");

    while (true)
    {
        sat_udp_run (&object->udp);
    }

    return sat_status_get_result (&status);
}

bool udp_controller_close (udp_controller_t *object)
{
    sat_status_t status = sat_udp_close (&object->udp);

    return sat_status_get_result (&status);
}