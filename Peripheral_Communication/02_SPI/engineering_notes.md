# SPI — Engineering Notes

What senior firmware engineers verify before raising SCK frequency.

## Mode verification script

On every new SPI device:

1. Read `WHO_AM_I` / JEDEC ID at default mode from datasheet.
2. If `0xFF` or `0x00`: check CS polarity, wiring, mode — not "bad chip" yet.
3. Logic analyzer: confirm idle SCK level and sample edge.

## CS GPIO rules

```c
/* Init: all CS high before SPI peripheral enabled */
gpio_set(CS_EEPROM, 1);
gpio_set(CS_ADC, 1);
gpio_set(CS_IMU, 1);
```

- **Never** leave CS floating — internal pull direction matters at reset.
- **DMA transfers:** CS stays low for entire message — do not toggle per byte unless protocol requires it.

## Clock speed selection

```
f_sck_max = min(mcu_max, slave_max, pcb_max)
```

PCB max drops with:

- Off-board wiring
- Multiple loads on MISO
- 3.3 V vs 1.8 V I/O

Scope **SCK at the slave pin**, not at MCU pin — rise time matters.

## Dummy cycles

Many ADCs and flash parts output undefined MISO on command byte — first valid data appears after 1–8 dummy clocks. Copy exact sequence from datasheet timing diagram, not from Stack Overflow snippet.

## DMA + cache (Cortex-M7)

SPI RX buffer in DMA-visible RAM; invalidate cache before CPU reads. Classic silent bug in industrial data loggers.

## Multi-slave without enough CS pins

Options:

- SPI mux (e.g. 74HC138 + logic)
- Chain devices that support daisy-chain (some ADCs)
- Separate SPI peripherals (SPI1 + SPI2)

Bit-banged CS on GPIO is fine — SCK stays hardware SPI.

## Code review red flags

- `HAL_SPI_Transmit` per byte with CS toggle each byte on flash read
- Mode hardcoded in header from eval board — production board uses different routing
- No timeout on SPI wait loops — watchdog death in field
- Reading 16-bit ADC as three bytes but assembling MSB first wrong

## Medical / industrial integrity

SPI config flash holding calibration constants:

- CRC or signature after read
- Compare against backup copy
- Log SPI error flags (`MODF`, `OVR`) if peripheral provides them

## When to prefer I²C

Many devices, low speed, short bus, need addressing — EEPROM + temp sensor on same bus. SPI when you need **throughput** or **streaming ADC**.

## Debug without logic analyzer

- Toggle a GPIO at CS assert/deassert — scope CS duration vs SCK packet length.
- Read ID register only — safe smoke test.
- Divide prescaler by 8 — if reads stabilize, SI/hold or ringing is suspect.

## Bit-bang bring-up

Acceptable for CS bit-bang + hardware SCK, or full bit-bang on two GPIOs during FPGA parallel bring-up. Not for multi-MHz production paths — CPU cost and jitter.
