#include "sntp.h"
#include <time.h>
#include "definitions.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_sntp.h"
#include "esp_log.h"
#include <lwip/netdb.h>


static void sntp_initialize (void);
static void sntp_time_sync_notification (struct timeval *tv);

void sntp_date_sync (void)
{
    sntp_initialize ();

    int retry = 0;
    const int retry_count = 15;
    while (sntp_get_sync_status () == SNTP_SYNC_STATUS_RESET && ++retry < retry_count)
    {
        ESP_LOGI (TAG, "Waiting for system time to be set... (%d/%d)", retry, retry_count);
        vTaskDelay (2000 / portTICK_PERIOD_MS);
    }
}

static void sntp_initialize (void)
{
    ESP_LOGI (TAG, "Initializing SNTP");

    esp_sntp_setoperatingmode (SNTP_OPMODE_POLL);

    esp_sntp_setservername (0, CONFIG_SNTP_TIME_SERVER);

    esp_sntp_set_time_sync_notification_cb (sntp_time_sync_notification);

    esp_sntp_init ();

    ESP_LOGI (TAG, "List of configured NTP servers:");

    for (uint8_t i = 0; i < SNTP_MAX_SERVERS; ++i)
    {
        if (esp_sntp_getservername (i))
        {
            ESP_LOGI (TAG, "server %d: %s", i, esp_sntp_getservername (i));
        }
        else
        {
            // we have either IPv4 or IPv6 address, let's print it
            char buff [INET6_ADDRSTRLEN];

            ip_addr_t const *ip = esp_sntp_getserver (i);

            if (ipaddr_ntoa_r (ip, buff, INET6_ADDRSTRLEN) != NULL)
            {
                ESP_LOGI (TAG, "server %d: %s", i, buff);
            }
        }
    }
}

static void sntp_time_sync_notification (struct timeval *tv)
{
    ESP_LOGI (TAG, "Notification of a time synchronization event");
}