#ifndef WEB_HANDLERS_H
#define WEB_HANDLERS_H

#include <sat.h>

int handlers_index (struct mg_connection *conn, void *data);
int handlers_sensors_get (struct mg_connection *conn, void *data);

#endif /* WEB_HANDLERS_H */