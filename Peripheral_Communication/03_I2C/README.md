# 03 — I2C (ESP32 / ESP-IDF)

**In plain English:** many chips share SDA/SCL; each has a 7-bit address.

## Demo

ESP-IDF I2C master **scans** addresses `0x08`–`0x77` and prints who ACKs.

| Signal | GPIO |
|--------|------|
| SDA | 21 |
| SCL | 22 |
| Speed | 100 kHz |

Use external pull-ups (e.g. 4.7 kΩ to 3.3 V) for reliable buses. Internal pull-ups are enabled for short breadboard wires.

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
