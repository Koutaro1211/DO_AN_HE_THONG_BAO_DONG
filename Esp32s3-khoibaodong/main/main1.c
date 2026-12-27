#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"

#include "wifi.h"
#include "uart.h"
#include "blynk_http.h"

static const char *TAG = "MAIN";

void app_main(void)
{
    ESP_LOGI(TAG, "Starting WiFi...");

    /* Khoi tao Wi-Fi */
    WIFI_Init();

    ESP_LOGI(TAG, "WiFi connected!");

    /* Khoi tao UART */
    UART_Init();

    ESP_LOGI(TAG, "UART initialized!");

    /* Khoi tao task doc Blynk */
    BaseType_t result = xTaskCreate(
        Blynk_HTTP_Task,
        "blynk_http_task",
        6144,
        NULL,
        5,
        NULL
    );

    if (result != pdPASS)
    {
        ESP_LOGE(TAG, "Cannot create Blynk HTTP task");
        return;
    }

    ESP_LOGI(TAG, "Blynk HTTP task started");
}