idf_build_get_property(target IDF_TARGET)
set(priv_requires "")

if(${target} STREQUAL "linux")
    list(APPEND priv_requires nvs_flash esp_event esp_netif lwip)
endif()

idf_component_register(SRCS "main.c"
                            "communication/udp_client.c"
                            "communication/sntp.c"
                            "communication/message.c"
                            "sensors/temperature.c"
                            "sensors/pressure.c"
                            "application/pressure_task.c"
                            "application/temperature_task.c"
                    PRIV_REQUIRES ${priv_requires}
                    INCLUDE_DIRS "."
                                 "communication/"
                                 "sensors/"
                                 "application/"
                    REQUIRES bmp280 dht nvs_flash esp_event esp_netif lwip)
