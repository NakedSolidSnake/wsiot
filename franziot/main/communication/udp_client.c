#include "udp_client.h"
#include "definitions.h"
#include <string.h>
#include "esp_log.h"
#include "lwip/err.h"
#include <lwip/netdb.h>

#if defined(CONFIG_EXAMPLE_IPV4)
#define HOST_IP_ADDR CONFIG_EXAMPLE_IPV4_ADDR
#else
#define HOST_IP_ADDR ""
#endif

#define PORT CONFIG_EXAMPLE_PORT

bool udp_client_init (udp_client_t *object)
{
    bool status = false;

    if (object != NULL)
    {
        object->destination_address.sin_addr.s_addr = inet_addr (HOST_IP_ADDR);
        object->destination_address.sin_family = AF_INET;
        object->destination_address.sin_port = htons (PORT);

        object->socket = socket (AF_INET, SOCK_DGRAM, IPPROTO_IP);
        if (object->socket > 0)
        {
            ESP_LOGI (TAG, "Socket created, sending to %s:%d", HOST_IP_ADDR, PORT);
            status = true;            
        }
    }

    return status;
}

bool udp_client_send (udp_client_t *object, void *buffer, uint16_t size)
{
    bool status = false;
    int error;

    if (object != NULL && buffer != NULL && size > 0)
    {
        error = sendto (object->socket,
                        buffer,
                        size,
                        0,
                        (struct sockaddr *)&object->destination_address,
                        sizeof (object->destination_address));
        if (error < 0)
        {
            ESP_LOGE (TAG, "Error occurred during sending: errno %d", errno);
        }
        else
        {
            status = true;
        }
    }

    return status;
}

bool udp_client_close (udp_client_t *object)
{
    bool status = false;

    if (object != NULL)
    {
        shutdown (object->socket, 0);
        close (object->socket);
        status = true;
    }

    return status;
}