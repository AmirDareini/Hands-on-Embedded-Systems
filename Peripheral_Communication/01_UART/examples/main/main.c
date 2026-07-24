/**
 * ESP32 UART demo (ESP-IDF)
 *
 * Uses UART1 in internal loopback: TX data is fed back to RX in hardware.
 * No external wire needed for this demo.
 *
 * Build / flash:
 *   idf.py set-target esp32
 *   idf.py build
 *   idf.py -p COMx flash monitor
 */
#include <stdio.h>
#include <string.h>

#include "driver/uart.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "uart_demo";

#define UART_PORT      UART_NUM_1
#define UART_BAUD      115200
#define UART_TX_GPIO   17
#define UART_RX_GPIO   16
#define BUF_SIZE       256

void app_main(void)
{
    const uart_config_t cfg = {
        .baud_rate  = UART_BAUD,
        .data_bits  = UART_DATA_8_BITS,
        .parity     = UART_PARITY_DISABLE,
        .stop_bits  = UART_STOP_BITS_1,
        .flow_ctrl  = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    ESP_ERROR_CHECK(uart_driver_install(UART_PORT, BUF_SIZE * 2, 0, 0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(UART_PORT, &cfg));
    ESP_ERROR_CHECK(uart_set_pin(UART_PORT, UART_TX_GPIO, UART_RX_GPIO,
                                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
    ESP_ERROR_CHECK(uart_set_loop_back(UART_PORT, true));

    const char *msg = "Hello UART";
    ESP_LOGI(TAG, "TX: \"%s\"", msg);
    uart_write_bytes(UART_PORT, msg, strlen(msg));

    uint8_t rx[64] = {0};
    int n = uart_read_bytes(UART_PORT, rx, sizeof(rx) - 1, pdMS_TO_TICKS(100));
    if (n > 0) {
        rx[n] = '\0';
        ESP_LOGI(TAG, "RX (%d bytes): \"%s\"", n, rx);
    } else {
        ESP_LOGE(TAG, "No data received");
    }
}
