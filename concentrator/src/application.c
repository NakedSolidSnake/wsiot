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

        sat_status_set (&status, true, "");
    }

    return status;
}

sat_status_t concentrator_run (concentrator_t *object)
{
    sat_status_t status = sat_status_set (&status, false, "concentrator run error");

    if (object != NULL)
    {

        sat_status_set (&status, true, "");
    }

    return status;
}

sat_status_t concentrator_close (concentrator_t *object)
{
    sat_status_t status = sat_status_set (&status, false, "concentrator close error");

    if (object != NULL)
    {

        sat_status_set (&status, true, "");
    }

    return status;
}