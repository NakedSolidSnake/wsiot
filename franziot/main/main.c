#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_event.h"
#include "nvs_flash.h"
#include "esp_netif.h"
#include "udp_client.h"
#include "protocol_examples_common.h"
#include "sntp.h"
#include "message.h"

void app_main (void)
{
    udp_client_t udp;    
    message_t message;

    ESP_ERROR_CHECK (nvs_flash_init ());
    ESP_ERROR_CHECK (esp_netif_init ());
    ESP_ERROR_CHECK (esp_event_loop_create_default ());

    ESP_ERROR_CHECK (example_connect ());
    
    udp_client_init (&udp);

    sntp_date_sync ();

    while (true)
    {
        message_format (&message, "temperature", 25.55);
        udp_client_send (&udp, &message, MESSAGE_BUFFER_SIZE);
        vTaskDelay (2000 / portTICK_PERIOD_MS);
    }
}