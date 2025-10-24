#ifndef REPOSITORY_CSV_H
#define REPOSITORY_CSV_H

#include <sat.h>
#include <sensor.h>

#define REPOSITORY_CSV_HEADER     "sensor,value,time"
#define REPOSITORY_CSV_FORMAT     "\n%d,%.2lf,%ld"
#define REPOSITORY_CSV_BUFFER     1024
#define REPOSITORY_CSV_TIME_OPEN  3600
#define REPOSITORY_CSV_PATH_SIZE  512       


typedef struct
{
    sat_file_t file;
    char buffer [REPOSITORY_CSV_BUFFER + 1];
    time_t last_open;
    char path [REPOSITORY_CSV_PATH_SIZE + 1];
} repository_csv_t;

typedef struct
{
    const char *path;
} repository_csv_args_t;

bool repository_csv_open (repository_csv_t *object, const repository_csv_args_t *const args);
bool repository_csv_append (repository_csv_t *object, sensor_t *sensor);

#endif /* REPOSITORY_CSV_H */