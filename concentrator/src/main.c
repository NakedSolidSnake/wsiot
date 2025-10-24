#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <application.h>

int main(int argc, char *argv[])
{
    sat_status_t status;

    concentrator_t concentrator;
    concentrator_args_t args =
    {
        .config_file = (argc > 1) ? argv [1] : NULL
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