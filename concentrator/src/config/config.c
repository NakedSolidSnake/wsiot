#include <config.h>
#include <sat.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define CONFIG_DEFAULT_UDP_PORT "1234"
#define CONFIG_DEFAULT_WEB_PORT "1234"
#define CONFIG_DEFAULT_UDP_BUFFER_SIZE 1024
#define CONFIG_DEFAULT_ASSETS_FOLDER "/development/assets"
#define CONFIG_DEFAULT_CSV_PATH "/tmp"

static void config_load_default_values (config_t *const object);
static void config_load_udp_default_values (config_t *const object);
static void config_load_web_default_values (config_t *const object);
static void config_udp_buffer_allocate (config_t *const object);
static void config_load_from_file (config_t *const object, const char *const path);

void config_load (config_t *const object, const char *const path)
{

    if (path != NULL && strlen (path) > 0)
    {
        config_load_from_file (object, path);

        printf ("A configuration file %s was provided, using its values\n", path);
    }
    else
    {
        config_load_default_values (object);

        puts ("No configuration file provided, using default values");
    }
}

void config_unload (config_t *const object)
{
    if (object != NULL)
    {
        if (object->udp.buffer.data != NULL)
        {
            free (object->udp.buffer.data);
            object->udp.buffer.data = NULL;
        }
    }
}

void config_print (const config_t *const object)
{
    printf ("UDP Port:          %s\n", object->udp.port);
    printf ("Web Port:          %s\n", object->web.port);
    printf ("UDP Buffer Size:   %u\n", object->udp.buffer.size);
    printf ("Assets Folder:     %s\n", object->web.assets_folder);
    printf ("CSV Path:          %s\n", object->csv_path);
}

static void config_load_default_values (config_t *const object)
{
    config_load_udp_default_values (object);
    config_load_web_default_values (object);

    /* load CSV path */
    strncpy (object->csv_path, CONFIG_DEFAULT_CSV_PATH, CONFIG_PATH_SIZE);
}

static void config_load_udp_default_values (config_t *const object)
{
    strncpy (object->udp.port, CONFIG_DEFAULT_UDP_PORT, CONFIG_PORT_SIZE);
    object->udp.buffer.size = CONFIG_DEFAULT_UDP_BUFFER_SIZE;
    config_udp_buffer_allocate (object);
}

static void config_load_web_default_values (config_t *const object)
{
    strncpy (object->web.port, CONFIG_DEFAULT_WEB_PORT, CONFIG_PORT_SIZE);
    strncpy (object->web.assets_folder, CONFIG_DEFAULT_ASSETS_FOLDER, CONFIG_PATH_SIZE);
}

static void config_load_from_file (config_t *const object, const char *const path)
{
    sat_properties_t properties;
    sat_status_t status;

    sat_properties_map_t map = 
    {
        .items = 
        {
            {.group = "udp",    .field = "port",          .type = sat_properties_type_string,  .size = sizeof (object->udp.port),          .data = object->udp.port},
            {.group = "udp",    .field = "buffer_size",   .type = sat_properties_type_integer, .size = sizeof (object->udp.buffer.size),   .data = &object->udp.buffer.size},
            {.group = "web",    .field = "port",          .type = sat_properties_type_string,  .size = sizeof (object->web.port),          .data = object->web.port},
            {.group = "web",    .field = "assets_folder", .type = sat_properties_type_string,  .size = sizeof (object->web.assets_folder), .data = object->web.assets_folder},
            {.group = "report", .field = "output_dir",    .type = sat_properties_type_string,  .size = sizeof (object->csv_path),          .data = object->csv_path},

        },
        .amount = 5
    };

    do
    {
        if (sat_file_exists ((char *)path) == false)
        {
            printf ("Configuration file %s does not exist, aborting\n", path);
            exit (EXIT_FAILURE);
        }

        status = sat_properties_open (&properties, (char *)path);
        if (sat_status_get_result (&status) == false)
        {
            printf ("Error to open file %s, aborting\n", path);
            exit (EXIT_FAILURE);
        }

        status = sat_properties_read (&properties, &map);
        if (sat_status_get_result (&status) == false)
        {
            printf ("Error to read properties from file %s, aborting\n", path);
            exit (EXIT_FAILURE);
        }

        config_udp_buffer_allocate (object);

    } while (false);
}

static void config_udp_buffer_allocate (config_t *const object)
{
    object->udp.buffer.data = malloc (object->udp.buffer.size);
    if (object->udp.buffer.data == NULL)
    {
        puts ("Error to allocate UDP buffer, aborting");
        exit (EXIT_FAILURE);
    }
}