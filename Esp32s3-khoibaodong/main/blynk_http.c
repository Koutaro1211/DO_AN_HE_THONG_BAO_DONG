#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#include "esp_http_client.h"
#include "esp_crt_bundle.h"
#include "esp_log.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "uart.h"
#include "blynk_config.h"
#include "blynk_http.h"

#define POLL_INTERVAL_MS 300 
#define RETRY_INTERVAL_MS 2000
#define RESPONSE_SIZE 64

static const char *TAG = "BLYNK_HTTP";

typedef struct
{
    char body[RESPONSE_SIZE];
    int length;
    int overflow;
} http_response_t;

static http_response_t response = {0};
static esp_http_client_handle_t http_client = NULL;


/* Nhan du lieu phan hoi HTTP */
static esp_err_t http_event_handler(
    esp_http_client_event_t *evt)
{
    if (evt->event_id == HTTP_EVENT_ON_DATA &&
        evt->user_data != NULL)
    {
        http_response_t *resp =
            (http_response_t *)evt->user_data;

        int remaining =
            RESPONSE_SIZE - 1 - resp->length;

        if (evt->data_len > remaining)
        {
            resp->overflow = 1;
            return ESP_OK;
        }

        memcpy(
            resp->body + resp->length,
            evt->data,
            evt->data_len
        );

        resp->length += evt->data_len;
        resp->body[resp->length] = '\0';
    }

    return ESP_OK;
}


/* Phan tich gia tri V0 */
static int Parse_V0(const char *body, int *value)
{
    char *end;
    long result = strtol(body, &end, 10);

    if (end == body)
        return -1;

    while (*end && isspace((unsigned char)*end))
        end++;

    if (*end != '\0')
        return -1;

    if (result != 0 && result != 1)
        return -1;

    *value = (int)result;

    return 0;
}


/* Khoi tao HTTPS Client */
static int HTTP_Init(void)
{
    char url[256];

    snprintf(
        url,
        sizeof(url),
        "https://%s/external/api/get?token=%s&v0",
        BLYNK_HOST,
        BLYNK_RECEIVER_AUTH_TOKEN
    );

    esp_http_client_config_t config = {
        .url = url,
        .method = HTTP_METHOD_GET,
        .timeout_ms = 5000,
        .crt_bundle_attach = esp_crt_bundle_attach,
        .event_handler = http_event_handler,
        .user_data = &response,
        .keep_alive_enable = true
    };

    http_client = esp_http_client_init(&config);

    if (http_client == NULL)
    {
        ESP_LOGE(TAG, "HTTP initialization failed");
        return -1;
    }

    return 0;
}


/* Doc trang thai Virtual Pin V0 */
static int Blynk_GetV0(int *value)
{
    if (http_client == NULL)
    {
        if (HTTP_Init() != 0)
            return -1;
    }

    response.length = 0;
    response.overflow = 0;
    response.body[0] = '\0';

    esp_err_t err =
        esp_http_client_perform(http_client);

    int status =
        esp_http_client_get_status_code(http_client);

    if (err != ESP_OK || status != 200)
    {
        ESP_LOGW(
            TAG,
            "HTTP GET failed: %s, status=%d",
            esp_err_to_name(err),
            status
        );

        return -1;
    }

    if (response.overflow)
    {
        ESP_LOGE(TAG, "Response buffer overflow");
        return -1;
    }

    ESP_LOGI(TAG, "Blynk V0 response: %s",
             response.body);

    if (Parse_V0(response.body, value) != 0)
    {
        ESP_LOGE(TAG, "Invalid V0 response");
        return -1;
    }

    return 0;
}


/* Task doc V0 va gui lenh UART */
void Blynk_HTTP_Task(void *pvParameters)
{
    int last_state = -1;

    while (1)
    {
        int state;

        if (Blynk_GetV0(&state) == 0)
        {
            if (state != last_state)
            {
                UART_Send(state ? '1' : '0');

                ESP_LOGI(
                    TAG,
                    "V0=%d, UART command sent",
                    state
                );

                last_state = state;
            }

            vTaskDelay(
                pdMS_TO_TICKS(POLL_INTERVAL_MS)
            );
        }
        else
        {
            ESP_LOGW(TAG, "Cannot read V0, retrying");

            vTaskDelay(
                pdMS_TO_TICKS(RETRY_INTERVAL_MS)
            );
        }
    }
}