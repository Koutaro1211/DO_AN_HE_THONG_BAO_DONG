#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

#include "esp_log.h"

#include "wifi.h"
#include "uart.h"
#include "blynk_tls.h"

static const char *TAG = "MAIN"; 

static QueueHandle_t alarm_queue;   //  


/* Task nhan du lieu UART tu ATmega328P */
void UART_Task(void *pvParameters) //
{
    char data;

    while (1) //
    {
        int len = UART_Read(&data, 1);

        if (len > 0)
        {
            int new_state = -1;

            if (data == '1')
            {
                new_state = 1;
            }
            else if (data == '0')
            {
                new_state = 0;
            }

            if (new_state != -1)
            {
                ESP_LOGI(TAG, "Received alarm: %d", new_state);

                /* Luu trang thai moi nhat vao Queue */
                xQueueOverwrite(alarm_queue, &new_state);
            }
        }
    }
}


/* Task gui trang thai len Blynk */
void Blynk_Task(void *pvParameters)
{
    int state;

    while (1)
    {
        /* Cho den khi co trang thai moi */
        if (xQueueReceive(alarm_queue, &state, portMAX_DELAY))
        {
            while (1)
            {
                ESP_LOGI(TAG, "Updating Blynk V0: %d", state);

                if (Blynk_UpdateReceiverV0(state) == 0)
                {
                    ESP_LOGI(TAG, "Blynk update successful");

                    break;
                }

                ESP_LOGW(TAG, "Update failed, retrying in 2 seconds");

                /* Cho 2 giay truoc khi thu lai */
                vTaskDelay(pdMS_TO_TICKS(2000));

                /* Neu co trang thai moi, uu tien trang thai moi */
                int latest_state;

                if (xQueueReceive(alarm_queue, &latest_state, 0))
                {
                    state = latest_state;
                }
            }
        }
    }
}


void app_main(void)
{
    ESP_LOGI(TAG, "Initializing system...");

    /* Khoi tao WiFi */
    WIFI_Init();

    /* Khoi tao UART */
    UART_Init();

    /* Tao Queue co suc chua 1 trang thai */
    alarm_queue = xQueueCreate(1, sizeof(int));

    if (alarm_queue == NULL)
    {
        ESP_LOGE(TAG, "Cannot create alarm queue");
        return;
    }

    ESP_LOGI(TAG, "Starting tasks...");

    /* Task nhan UART */
    xTaskCreate(
        UART_Task,
        "uart_task",
        4096,
        NULL,
        6,
        NULL
    );

    /* Task gui Blynk */
    xTaskCreate(
        Blynk_Task,
        "blynk_task",
        6144,
        NULL,
        5,
        NULL
    );
}
