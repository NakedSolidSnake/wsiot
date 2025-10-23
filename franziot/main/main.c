#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_event.h"
#include "nvs_flash.h"
#include "esp_netif.h"
#include "udp_client.h"
#include "protocol_examples_common.h"
#include "sntp.h"
#include "message.h"
#include "temperature.h"
#include "pressure.h"

void app_main(void)
{
    udp_client_t udp;    
    message_t message;

    temperature_t temperature;
    temperature_values_t values;

    temperature_args_t args =
    {
        .pin = 17
    };

    pressure_t pressure;
    pressure_args_t pressure_args = 
    {
        .pin = 
        {
            .scl = 9,
            .sda = 8
        }
    };

    pressure_values_t pressure_values;

    ESP_ERROR_CHECK (nvs_flash_init ());
    ESP_ERROR_CHECK (esp_netif_init ());
    ESP_ERROR_CHECK (esp_event_loop_create_default ());

    ESP_ERROR_CHECK (example_connect ());

    udp_client_init (&udp);

    sntp_date_sync ();

    temperature_init (&temperature);
    temperature_open (&temperature, &args);

    pressure_init (&pressure);
    pressure_open (&pressure, &pressure_args);


    while (true)
    {
        temperature_get_values (&temperature, &values);

        message_format (&message, "temperature", values.temperature);
        udp_client_send (&udp, &message, MESSAGE_BUFFER_SIZE);

        message_format (&message, "humidity", values.humidity);
        udp_client_send (&udp, &message, MESSAGE_BUFFER_SIZE);

        pressure_get_values (&pressure, &pressure_values);

        message_format (&message, "barometry", pressure_values.pressure);
        udp_client_send (&udp, &message, MESSAGE_BUFFER_SIZE);


        vTaskDelay (2000 / portTICK_PERIOD_MS);
    }
}