#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

#define CONFIG_PORT_SIZE 6
#define CONFIG_PATH_SIZE 256

typedef struct 
{
    struct 
    {
        char port [CONFIG_PORT_SIZE + 1];

        struct 
        {
            char *data;
            uint16_t size;
        } buffer;
    } udp;

    struct 
    {
        char port [CONFIG_PORT_SIZE + 1];
        char assets_folder [CONFIG_PATH_SIZE + 1];
    } web;

    char csv_path [CONFIG_PATH_SIZE + 1];
} config_t;

void config_load (config_t *const object, const char *const path);
void config_unload (config_t *const object);
void config_print (const config_t *const object);

#endif /* CONFIG_H */