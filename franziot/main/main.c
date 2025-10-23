#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_event.h"
#include "nvs_flash.h"
#include "esp_netif.h"
#include "udp_client.h"
#include <string.h>
#include "protocol_examples_common.h"

void app_main (void)
{
    udp_client_t udp;    
    char *message = "I'm Franziot";

    ESP_ERROR_CHECK (nvs_flash_init ());
    ESP_ERROR_CHECK (esp_netif_init ());
    ESP_ERROR_CHECK (esp_event_loop_create_default ());

    ESP_ERROR_CHECK (example_connect ());

    udp_client_init (&udp);

    while (true)
    {
        udp_client_send (&udp, message, strlen (message));
        vTaskDelay (2000 / portTICK_PERIOD_MS);
    }
}