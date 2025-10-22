#include <web_handlers.h>
#include <string.h>
#include <stdlib.h>
#include <web_utils.h>
#include <service.h>

#define MESSAGE_BUFFER  1024

const char *const index_html_template =
    "<!DOCTYPE html>\n"
    "<html>\n"
    "<head>\n"
    "    <title>WSIOT</title>\n"
    "    <link rel=\"stylesheet\" href=\"style.css\">\n"
    "</head>\n"
    "<body>\n"
    "    <h1>Temperature: %.2f</h1>\n"
    "    <h1>Humidity: %.2f</h1>\n"
    "    <h1>Barometry: %.0f</h1>\n"
    "</body>\n"
    "</html>\n";

int handlers_index (struct mg_connection *conn, void *data)
{
    char message [MESSAGE_BUFFER + 1] = {0};

    service_t *service = (service_t *)data;

    int http_status = sat_webserver_http_status_not_found;

    const struct mg_request_info *ri = mg_get_request_info (conn);

    if (strcmp (ri->local_uri, "/") == 0)
    {
        sensor_t sensors [SERVICE_SENSOR_AMOUNT];
        
        service_sensor_get_all (service, sensors);

        snprintf (message, MESSAGE_BUFFER, index_html_template, sensors[0].value, sensors[1].value, sensors[2].value);

        web_response_t response =
        {
            .buffer = message,
            .size = strlen (message),
            .content_type = "text/html; charset=utf-8",
            .status_code = sat_webserver_http_status_ok
        };

        http_status = send_response (conn, &response);
    }

    return http_status;
}