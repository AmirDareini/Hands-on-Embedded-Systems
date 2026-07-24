# 02 — SPI (ESP32 / ESP-IDF)

**In plain English:** the MCU (master) clocks data to/from a selected device.

## Demo

ESP-IDF **SPI2** master, mode 0. Short **MOSI↔MISO** to see a loopback echo without a sensor.

| Signal | GPIO |
|--------|------|
| MOSI | 23 |
| MISO | 19 |
| SCLK | 18 |
| CS | 5 |

## Build & flash

```bash
cd examples
idf.py set-target esp32
idf.py build
idf.py -p COMx flash monitor
```

## Want more?

- [engineering_notes.md](engineering_notes.md)
- [real_world_examples.md](real_world_examples.md)
