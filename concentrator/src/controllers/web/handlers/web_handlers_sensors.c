#include <web_handlers.h>
#include <web_utils.h>
#include <sensor_message_serializer.h>
#include <service.h>
#include <string.h>

#define MESSAGE_BUFFER  1024

int handlers_sensors_get (struct mg_connection *conn, void *data)
{
    char message [MESSAGE_BUFFER + 1] = {0};

    service_t *service = (service_t *)data;

    int http_status = sat_webserver_http_status_not_found;

    sensor_t sensors [SERVICE_SENSOR_AMOUNT];
    sensor_message_t sensors_message [SERVICE_SENSOR_AMOUNT];
    
    service_sensor_get_all (service, sensors);

    sensor_message_list_from_entity_list (sensors_message, sensors);

    sensor_message_list_serializer (sensors_message, message, sizeof (message));

    web_response_t response =
    {
        .buffer = message,
        .size = strlen (message),
        .content_type = "application/json; charset=utf-8",
        .status_code = sat_webserver_http_status_ok
    };

    http_status = send_response (conn, &response);

    return http_status;
}