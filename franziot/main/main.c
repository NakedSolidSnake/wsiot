#include "tasks.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_event.h"
#include "nvs_flash.h"
#include "esp_netif.h"
#include "protocol_examples_common.h"
#include "sntp.h"
#include "udp_client.h"

void app_main (void)
{
    static udp_client_t udp;

    ESP_ERROR_CHECK (nvs_flash_init ());
    ESP_ERROR_CHECK (esp_netif_init ());
    ESP_ERROR_CHECK (esp_event_loop_create_default ());

    ESP_ERROR_CHECK (example_connect ());

    udp_client_init (&udp);

    sntp_date_sync ();
    
    xTaskCreate (temperature_task, "temperature_task", 4096, &udp, 5, NULL);
    xTaskCreate (pressure_task, "pressure_task", 4096, &udp, 5, NULL);
}