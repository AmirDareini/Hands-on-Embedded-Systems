# 01 — UART (ESP32 / ESP-IDF)

**In plain English:** two pins talk with TX/RX at an agreed baud rate.

## Demo

`examples/` is an ESP-IDF app. It configures **UART1** at 115200 8N1 and enables **internal loopback** so TX data returns on RX (no jumper wire).

| Setting | Default |
|---------|---------|
| Port | UART1 |
| Baud | 115200 |
| TX GPIO | 17 |
| RX GPIO | 16 |

## Build & flash

```bash
cd examples
idf.py set-target esp32
idf.py build
idf.py -p COMx flash monitor
```

Expected log: `TX: "Hello UART"` then the same string on RX.

## Hardware (optional)

For a real partner device: disable loopback in code (`uart_set_loop_back(..., false)`), cross TX↔RX, share GND.

## Want more?

- [engineering_notes.md](engineering_notes.md)
- [real_world_examples.md](real_world_examples.md)
