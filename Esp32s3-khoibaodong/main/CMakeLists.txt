idf_component_register(
    SRCS
        "main1.c"
        "uart.c"
        "wifi.c"
        "blynk_http.c"

    INCLUDE_DIRS
        "."

    REQUIRES
        esp_driver_uart
        esp_wifi
        esp_event
        esp_netif
        nvs_flash
        esp_http_client
        mbedtls
)