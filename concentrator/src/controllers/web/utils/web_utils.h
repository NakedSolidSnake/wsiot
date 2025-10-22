#ifndef WEB_UTILS_H
#define WEB_UTILS_H

#include <sat.h>
#include <stdint.h>

typedef struct 
{
    const char *const buffer;
    uint16_t size;
    const char *const content_type;
    int status_code;
} web_response_t;

int send_response (struct mg_connection *connection, const web_response_t *const web_response);

#endif /* WEB_UTILS_H */