#include <repository_csv.h>
#include <string.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

static bool repository_csv_check_directory (const char *const path);
static bool repository_csv_create_new_file (repository_csv_t *const object);

bool repository_csv_open (repository_csv_t *object, const repository_csv_args_t *const args)
{
    bool status = false;

    if (object != NULL && args != NULL && repository_csv_check_directory (args->path) == true)
    {
        memset (object->path, 0, REPOSITORY_CSV_PATH_SIZE);
        strncpy (object->path, args->path, REPOSITORY_CSV_PATH_SIZE);

        status = true;
    }

    return status;
}

bool repository_csv_append (repository_csv_t *object, sensor_t *sensor)
{
    bool status = false;

    if (object != NULL && sensor != NULL)
    {
        repository_csv_create_new_file (object);

        memset (object->buffer, 0, REPOSITORY_CSV_BUFFER);
        snprintf (object->buffer, REPOSITORY_CSV_BUFFER, REPOSITORY_CSV_FORMAT, sensor->type, sensor->value, sensor->epoch);
        sat_file_write (&object->file, object->buffer, strlen (object->buffer));
        status = true;
    }

    return status;
}

static bool repository_csv_check_directory (const char *const path)
{
    bool status = false;

    do
    {
        if (path == NULL)
        {
            break;
        }

        if (strlen (path) == 0)
        {
            break;
        }

        struct stat path_stat;

        if (stat (path, &path_stat) != 0)
        {
            // Path does not exist
            break;
        }

        if (S_ISDIR (path_stat.st_mode) == 0)
        {
            // Path is not a directory
            break;
        }

        if (access (path, W_OK) != 0)
        {
            // Path is not writable
            break;
        }

        status = true;

    } while (false);

    return status;
}

static bool repository_csv_create_new_file (repository_csv_t *const object)
{
    bool status = false;

    time_t current = sat_time_get_epoch_now ();

    if (current > (object->last_open + REPOSITORY_CSV_TIME_OPEN))
    {
        memset (object->buffer, 0, REPOSITORY_CSV_BUFFER);
        snprintf (object->buffer, REPOSITORY_CSV_BUFFER, "%s/%ld.csv", object->path, current);

        sat_file_close (&object->file);
        sat_file_open (&object->file, object->buffer, sat_file_mode_append);
        sat_file_write (&object->file, REPOSITORY_CSV_HEADER, strlen (REPOSITORY_CSV_HEADER));
        object->last_open = current;
        status = true;
    }
    return status;
}