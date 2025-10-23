#include "tasks.h"
#include "pressure.h"
#include "definitions.h"
#include "esp_log.h"
#include "udp_client.h"
#include "message.h"

void pressure_task (void *parameters)
{
    udp_client_t *udp = (udp_client_t *)parameters;

    pressure_t pressure;
    message_t message;

    pressure_args_t args =
    {
        .pin.scl = 9,
        .pin.sda = 8
    };

    pressure_values_t values;

    if (pressure_init (&pressure) == false || 
        pressure_open (&pressure, &args) == false)
    {
        while (true)
        {
            ESP_LOGI (TAG, "Erro pressure Init");
            vTaskDelay (2000 / portTICK_PERIOD_MS);
        }
    }

    while (true)
    {
        if (pressure_get_values (&pressure, &values) == false)
        {
            ESP_LOGI (TAG, "Erro Pressure Get Values");
        }

        message_format (&message, "barometry", values.pressure);
        udp_client_send (udp, &message, MESSAGE_BUFFER_SIZE);

        vTaskDelay (4000 / portTICK_PERIOD_MS);
    }
}