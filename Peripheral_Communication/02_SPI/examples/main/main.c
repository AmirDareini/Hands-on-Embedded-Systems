/**
 * ESP32 SPI master demo (ESP-IDF)
 *
 * SPI2 master, mode 0. Short MOSI↔MISO for a loopback test (no sensor needed).
 * With a real sensor: remove the loopback wire and use that chip's CS/protocol.
 *
 * Default pins (ESP32 DevKit):
 *   MOSI=23  MISO=19  SCLK=18  CS=5
 *
 * Build / flash:
 *   idf.py set-target esp32
 *   idf.py build
 *   idf.py -p COMx flash monitor
 */
#include <stdio.h>
#include <string.h>

#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "esp_log.h"

static const char *TAG = "spi_demo";

#define PIN_MOSI  23
#define PIN_MISO  19
#define PIN_SCLK  18
#define PIN_CS    5

void app_main(void)
{
    spi_bus_config_t bus = {
        .mosi_io_num     = PIN_MOSI,
        .miso_io_num     = PIN_MISO,
        .sclk_io_num     = PIN_SCLK,
        .quadwp_io_num   = -1,
        .quadhd_io_num   = -1,
        .max_transfer_sz = 32,
    };
    ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &bus, SPI_DMA_CH_AUTO));

    spi_device_interface_config_t dev = {
        .clock_speed_hz = 1000 * 1000,
        .mode           = 0,
        .spics_io_num   = PIN_CS,
        .queue_size     = 1,
    };
    spi_device_handle_t handle;
    ESP_ERROR_CHECK(spi_bus_add_device(SPI2_HOST, &dev, &handle));

    /* Loopback: what we send on MOSI should return on MISO if pins are shorted. */
    uint8_t tx[2] = { 0xA5, 0x5A };
    uint8_t rx[2] = { 0 };

    spi_transaction_t t = {
        .length    = 8 * sizeof(tx),
        .tx_buffer = tx,
        .rx_buffer = rx,
    };
    ESP_ERROR_CHECK(spi_device_transmit(handle, &t));

    ESP_LOGI(TAG, "TX: %02X %02X", tx[0], tx[1]);
    ESP_LOGI(TAG, "RX: %02X %02X", rx[0], rx[1]);

    if (rx[0] == tx[0] && rx[1] == tx[1]) {
        ESP_LOGI(TAG, "Loopback OK (MOSI shorted to MISO)");
    } else {
        ESP_LOGW(TAG, "No loopback echo — short MOSI↔MISO, or attach a real slave");
    }
}
