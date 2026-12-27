 #include "driver/uart.h"
#include "esp_err.h"
#include "uart.h"

#define UART_PORT UART_NUM_1
#define BAUD_RATE 9600
#define UART_TX_GPIO 4  

void UART_Init(void)
{
    const uart_config_t uart_config = {
        .baud_rate = BAUD_RATE,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT
    };

    ESP_ERROR_CHECK(uart_driver_install(
        UART_PORT, 1024, 0, 0, NULL, 0
    ));

    ESP_ERROR_CHECK(uart_param_config(
        UART_PORT, &uart_config
    ));

    ESP_ERROR_CHECK(uart_set_pin(
        UART_PORT,
        UART_TX_GPIO,
        UART_PIN_NO_CHANGE,
        UART_PIN_NO_CHANGE,
        UART_PIN_NO_CHANGE
    ));
}

void UART_Send(char data)
{
    uart_write_bytes(UART_PORT, &data, 1);
}