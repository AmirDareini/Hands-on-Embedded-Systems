/**
 * ESP32 I2C master demo (ESP-IDF)
 *
 * Scans the bus for devices (ACK at each 7-bit address).
 * Needs external pull-ups on SDA/SCL (often 4.7k to 3.3V), unless your
 * board / sensor module already has them.
 *
 * Default pins (ESP32 DevKit): SDA=21  SCL=22
 *
 * Build / flash:
 *   idf.py set-target esp32
 *   idf.py build
 *   idf.py -p COMx flash monitor
 */
#include <stdio.h>

#include "driver/i2c_master.h"
#include "esp_log.h"

static const char *TAG = "i2c_demo";

#define I2C_PORT   I2C_NUM_0
#define PIN_SDA    21
#define PIN_SCL    22
#define I2C_HZ     100000

void app_main(void)
{
    i2c_master_bus_config_t bus_cfg = {
        .i2c_port   = I2C_PORT,
        .sda_io_num = PIN_SDA,
        .scl_io_num = PIN_SCL,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true, /* OK for short wires; prefer external Rp */
    };
    i2c_master_bus_handle_t bus;
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_cfg, &bus));

    ESP_LOGI(TAG, "Scanning I2C bus (SDA=%d SCL=%d)...", PIN_SDA, PIN_SCL);

    int found = 0;
    for (uint8_t addr = 0x08; addr < 0x78; addr++) {
        esp_err_t err = i2c_master_probe(bus, addr, 50);
        if (err == ESP_OK) {
            ESP_LOGI(TAG, "  found device at 0x%02X", addr);
            found++;
        }
    }

    if (found == 0) {
        ESP_LOGW(TAG, "No devices — check wiring and pull-ups");
    } else {
        ESP_LOGI(TAG, "Scan done (%d device(s))", found);
    }
}
