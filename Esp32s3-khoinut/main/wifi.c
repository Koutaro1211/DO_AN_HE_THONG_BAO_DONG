#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"

#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"

#include "wifi.h"
#include "nvs_flash.h"

#define WIFI_SSID "SENOU"
#define WIFI_PASS "12345679"

static const char *TAG = "WIFI";

static EventGroupHandle_t wifi_event_group;

#define WIFI_CONNECTED_BIT BIT0

static void wifi_event_handler(
    void *arg,
    esp_event_base_t event_base,
    int32_t event_id,
    void *event_data)
{
    if (event_base == WIFI_EVENT &&
        event_id == WIFI_EVENT_STA_START)
    {
        esp_wifi_connect();
    }
    else if (event_base == WIFI_EVENT &&
             event_id == WIFI_EVENT_STA_DISCONNECTED)
    {
        ESP_LOGI(TAG, "WiFi disconnected, reconnecting...");
        xEventGroupClearBits(wifi_event_group, WIFI_CONNECTED_BIT);
        esp_wifi_connect();
    }
    else if (event_base == IP_EVENT &&
             event_id == IP_EVENT_STA_GOT_IP)
    {
        ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;

        ESP_LOGI(TAG, "Connected! IP: " IPSTR,
                 IP2STR(&event->ip_info.ip));

        xEventGroupSetBits(wifi_event_group, WIFI_CONNECTED_BIT);
    }
}

void WIFI_Init(void)
{
    // Khoi tao NVS
    esp_err_t ret = nvs_flash_init();// Khởi tạo bộ nhớ flash không bay hơi (NVS) để lưu trữ dữ liệu cấu hình WiFi. Nếu NVS đã đầy hoặc phiên bản mới được tìm thấy, xóa NVS và khởi tạo lại.

    if (ret == ESP_ERR_NVS_NO_FREE_PAGES ||
        ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }

    ESP_ERROR_CHECK(ret);

    // Khoi tao WiFi
    wifi_event_group = xEventGroupCreate();

    if (wifi_event_group == NULL)
    {
        ESP_LOGE(TAG, "Cannot create WiFi event group");
        return;
    } // Tạo một nhóm sự kiện FreeRTOS để quản lý trạng thái kết nối WiFi.

    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    esp_netif_create_default_wifi_sta();// Tạo một giao diện mạng mặc định cho chế độ WiFi Station (STA).

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT(); // Lấy cấu hình mặc định cho WiFi, bao gồm các thông số như bộ đệm RX/TX, chế độ bảo mật, v.v.

    ESP_ERROR_CHECK(esp_wifi_init(&cfg));// Khởi tạo WiFi với cấu hình đã lấy ở trên. Nếu khởi tạo thất bại, chương trình sẽ dừng và báo lỗi.

    ESP_ERROR_CHECK(esp_event_handler_register( // Đăng ký hàm xử lý sự kiện WiFi để nhận thông báo về các sự kiện liên quan đến WiFi, như kết nối, ngắt kết nối, v.v.
        WIFI_EVENT,
        ESP_EVENT_ANY_ID,
        &wifi_event_handler,
        NULL
    ));

    ESP_ERROR_CHECK(esp_event_handler_register(// Đăng ký hàm xử lý sự kiện IP để nhận thông báo khi thiết bị nhận được địa chỉ IP từ mạng WiFi.
        IP_EVENT,
        IP_EVENT_STA_GOT_IP,
        &wifi_event_handler,
        NULL
    ));

    wifi_config_t wifi_config = {0};// Khởi tạo cấu trúc wifi_config_t để lưu trữ thông tin cấu hình WiFi, bao gồm SSID và mật khẩu của mạng WiFi mà thiết bị sẽ kết nối.

    strcpy((char *)wifi_config.sta.ssid, WIFI_SSID);
    strcpy((char *)wifi_config.sta.password, WIFI_PASS);

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));

    ESP_ERROR_CHECK(esp_wifi_set_config(
        WIFI_IF_STA,
        &wifi_config
    ));

    ESP_ERROR_CHECK(esp_wifi_start());

    xEventGroupWaitBits(
        wifi_event_group,
        WIFI_CONNECTED_BIT,
        pdFALSE,
        pdTRUE,
        portMAX_DELAY
    );
}