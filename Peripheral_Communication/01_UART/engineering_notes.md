# UART — Engineering Notes

Bench habits for serial links — not a repeat of README theory.

## Baud rate budget spreadsheet

Before locking 921600 on a cost-reduced crystal:

```
total_error_ppm = tx_ppm + rx_ppm + brr_quantization_ppm
```

If total exceeds ~2–3 % (check your specific RM), pick a lower baud or a tighter clock source. GPS modules and motor drives are unforgiving at boot.

## Buffer sizing rule of thumb

```
rx_buf >= 2 * max_frame_length + worst_case_isr_latency_bytes
```

For AT-command Wi-Fi: longest `+IPD` payload plus headers. For Modbus RTU: 256-byte ADU bound. Medical event loggers: size for **peak burst during flash erase** when CPU stalls.

## ISR vs DMA

| Traffic | Pattern |
|---------|---------|
| Debug printf | Blocking TX or small IRQ + ring |
| GNSS 10 Hz NMEA | IRQ + ring, parse in task |
| High-speed logging | DMA circular + idle-line interrupt |
| Bootloader | Polling OK — nothing else running |

DMA reduces CPU load but adds descriptor setup and cache coherency concerns on Cortex-M7.

## Never in UART ISR

- `printf` / `malloc`
- String parsing with `sscanf`
- Flash writes
- Mutex lock (unless you know priority inheritance cold)

Push bytes, set flag, leave.

## RS-485 direction pin timing

```c
gpio_set(DE, 1);
uart_write(buf, len);
while (!(UART->SR & TC)) { /* wait shift complete */ }
gpio_set(DE, 0);
```

Cutting DE early truncates last byte; leaving DE high too long blocks other masters.

## Error flags are not decorative

- **ORE (overrun):** you did not read DR fast enough — flush and recover protocol state.
- **FE (framing):** baud/noise/start bit — scope the line.
- **NE (noise):** EMI — check grounding, cable routing near VFDs.

Clear flags per reference manual sequence — on some parts, reading DR clears multiple bits.

## Multi-drop without RS-485

You cannot wire three TTL TX outputs together. Use:

- Separate UART ports
- External mux
- RS-485 transceiver + protocol addressing

## Code review red flags

- `while (!(SR & RXNE))` without timeout in bootloader
- Hard-coded `115200` in twelve files
- RX callback calling `HAL_UART_Transmit` blocking
- Ignoring half-duplex DE on "Modbus-ready" board

## Audit / medical logging

For IEC 62304 adjacent systems, document:

- Baud, parity, flow control on interface control document
- Lost-byte policy (drop vs reset link)
- CRC layer if UART carries clinical-adjacent events

## Host simulation habit

Model frames in C before hardware (see `examples/`). Feed recorded logic-analyzer CSV bytes into a host test — catches parser bugs cheaply.

## When SWO/ITM beats UART

On Cortex-M3+ with debug connector, SWO trace avoids pin mux and baud limits — but field units won't have it. UART remains the universal bring-up fallback.
