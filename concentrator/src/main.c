#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <application.h>

#define UDP_BUFFER_SIZE 1024
#define SERVICE_PORT "1234"

int main(int argc, char *argv[])
{
    sat_status_t status;

    char buffer [UDP_BUFFER_SIZE];

    concentrator_t concentrator;
    concentrator_args_t args =
    {
        .udp =
        {
            .buffer = buffer,
            .buffer_size = UDP_BUFFER_SIZE,
            .port = SERVICE_PORT
        },
        /* Configuração para o web */
        .web =
        {
            .port = SERVICE_PORT,
            .assets_folder = "/development/assets"
        },
        .path = "/tmp"
    };

    do
    {
        status = concentrator_init (&concentrator);
        if (sat_status_get_result (&status) == false)
        {
            break;
        }

        status = concentrator_open (&concentrator, &args);
        if (sat_status_get_result (&status) == false)
        {
            break;
        }

        status = concentrator_run (&concentrator);
        if (sat_status_get_result (&status) == false)
        {
            break;
        }

        else
            status = concentrator_close (&concentrator);

    } while (false);

    printf ("%s\n", sat_status_get_motive (&status));

    return sat_status_get_result (&status) == true ? EXIT_SUCCESS : EXIT_FAILURE;
}