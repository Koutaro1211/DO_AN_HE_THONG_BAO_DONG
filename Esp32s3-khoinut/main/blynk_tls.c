
#include <stdio.h>

#include "esp_http_client.h"
#include "esp_crt_bundle.h"
#include "esp_log.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "blynk_config.h"
#include "blynk_tls.h"

static const char *TAG = "BLYNK";

static esp_http_client_handle_t http_client = NULL; //


/* Xu ly su kien HTTP */
static esp_err_t http_event_handler(esp_http_client_event_t *evt)
{
    if (evt->event_id == HTTP_EVENT_ON_DATA) 
    {
        ESP_LOGI(TAG, "Blynk response: %.*s",
                 evt->data_len,
                 (char *)evt->data);
    }

    return ESP_OK;
}


/* Cap nhat Virtual Pin V0 tren Blynk */
int Blynk_UpdateReceiverV0(int value)
{
    char url[256];

    snprintf(url, sizeof(url),
        "https://%s/external/api/update?token=%s&v0=%d",
        BLYNK_HOST,
        BLYNK_RECEIVER_AUTH_TOKEN,
        value ? 1 : 0
    );

    /* Khoi tao HTTP client neu chua co */
    if (http_client == NULL)
    {
        esp_http_client_config_t config = {
            .url = url,
            .method = HTTP_METHOD_GET,
            .timeout_ms = 5000,
            .crt_bundle_attach = esp_crt_bundle_attach,
            .event_handler = http_event_handler,
            .keep_alive_enable = true,
            .keep_alive_idle = 5,
            .keep_alive_interval = 5,
            .keep_alive_count = 3
        };

        http_client = esp_http_client_init(&config);

        if (http_client == NULL)
        {
            ESP_LOGE(TAG, "HTTP client initialization failed");
            return -1;
        }
    }

    /* Cap nhat URL theo trang thai moi */
    if (esp_http_client_set_url(http_client, url) != ESP_OK)
    {
        ESP_LOGE(TAG, "Cannot update HTTP URL");
        return -1;
    }

    /* Gui yeu cau HTTP, thu toi da 3 lan */
    for (int attempt = 1; attempt <= 3; attempt++)
    {
        ESP_LOGI(TAG, "HTTP attempt %d", attempt);

        esp_err_t err = esp_http_client_perform(http_client);

        int status = esp_http_client_get_status_code(http_client);

        if (err == ESP_OK && status == 200)
        {
            ESP_LOGI(TAG, "Receiver V0 updated: %d",
                     value ? 1 : 0);

            return 0;
        }

        ESP_LOGW(TAG,
                 "HTTP attempt %d failed: %s, status=%d",
                 attempt,
                 esp_err_to_name(err),
                 status);

        /* Dong ket noi loi de thu lai */
        esp_http_client_close(http_client);

        if (attempt < 3)
        {
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }

    ESP_LOGE(TAG, "Receiver V0 update failed after 3 attempts");

    return -1;
}
