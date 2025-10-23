#include "tasks.h"
#include "temperature.h"
#include "definitions.h"
#include "esp_log.h"
#include "udp_client.h"
#include "message.h"

void temperature_task (void *parameters)
{
    udp_client_t *udp = (udp_client_t *)parameters;

    temperature_t temperature;
    message_t message;

    temperature_args_t args =
    {
        .pin = 17
    };

    temperature_values_t values;

    if (temperature_init (&temperature) == false || 
        temperature_open (&temperature, &args) == false)
    {
        while (true)
        {
            ESP_LOGI (TAG, "Erro Temperature Init: %d", temperature.pin);
            vTaskDelay (2000 / portTICK_PERIOD_MS);
        }
    }

    while (true)
    {
        if (temperature_get_values (&temperature, &values) == false)
        {
            ESP_LOGI (TAG, "Erro Temperature Get Values");
        }

        message_format (&message, "temperature", values.temperature);
        udp_client_send (udp, &message, MESSAGE_BUFFER_SIZE);

        message_format (&message, "humidity", values.humidity);
        udp_client_send (udp, &message, MESSAGE_BUFFER_SIZE);

        vTaskDelay (4000 / portTICK_PERIOD_MS);
    }
}