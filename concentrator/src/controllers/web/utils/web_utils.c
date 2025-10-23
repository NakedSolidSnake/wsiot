#include <web_utils.h>
#include <string.h>

int send_response (struct mg_connection *connection, const web_response_t *const web_response)
{
    sat_webserver_response_t response;

    memset (&response, 0, sizeof (sat_webserver_response_t));

    sat_webserver_response_set_payload (&response, (char *)web_response->buffer, web_response->size);
    sat_webserver_response_set_status (&response, web_response->status_code);

    sat_webserver_response_header_add (&response, 
                                       "Content-Type",
                                       (char *)web_response->content_type);

    sat_webserver_response_header_add (&response, 
                                       "Access-Control-Allow-Origin",
                                       "*");

    sat_webserver_response_send (connection, response);


    return web_response->status_code;
}