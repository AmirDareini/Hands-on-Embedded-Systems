# I2C — Engineering Notes

Practice from the bench and from code review — not a repeat of the README theory.

## Always draw the 7-bit address on schematics

Datasheets give `0x48`. Firmware logs should say `0x48 (7-bit)`, not `0x90` unless you label it "8-bit write frame." Arduino `Wire.beginTransmission(0x48)` uses 7-bit — good. Mixing conventions in one team causes week-long bugs.

## Bus map header per board

Maintain `board_i2c_map.h`:

```c
#define I2C_ADDR_LM75_TEMP   0x48u
#define I2C_ADDR_EEPROM      0x50u
#define I2C_ADDR_IMU         0x68u
```

Link each define to schematic net name and PCB silkscreen. Medical and automotive reviews ask for this traceability.

## Probe before complex init

Before initializing a sensor driver:

1. Run a scanner (see `i2c_scan.c`).
2. If NACK — check power, reset pin, ADDR straps, pull-ups **before** reading register PDFs.

## HAL timeout vs NACK

`HAL_I2C_Mem_Read` returning `HAL_ERROR` can mean:

- Address NACK (device absent / wrong addr)
- Bus stuck (pull-up, short, slave holding SDA)
- Clock stretching timeout (slow EEPROM write cycle)
- ISR latency starving the I²C state machine

Log `hi2c->ErrorCode` and use a scope on the **first** failing transaction.

## Repeated START is not optional for many sensors

LM75, TMP102, most IMUs: write register pointer → **Sr** → read data. Skipping repeated START and issuing STOP then START works on some parts, fails silently on others.

## EEPROM and long write cycles

AT24Cxx pages need 5–10 ms internal write. During that time the device **stretches the clock** (holds SCL LOW) or NACKs polls. Your driver must retry or wait — blasting the next write causes data loss.

## Multi-master

Rare on small MCUs, common with a Linux SOM + MCU on one bus. Use arbitration-aware hardware, define ownership of each address, or split with an I²C switch (PCA9548).

## CRC / PEC on SMBus

Industrial PMICs and battery gauges often require PEC byte. Plain I²C read is insufficient — check if the part is SMBus-compliant.

## EMI on robot arms

We've seen IMU NACK bursts when VFDs ramp — scope showed capacitive coupling onto SDA. Fixes: shorter harness, ground return pairing, optional series damping (33–100 Ω) near MCU pin (verify rise time still meets spec).

## Host simulation habit

Model open-drain + ACK before hardware arrives (see `examples/`). Unit-test address map and register read sequences on CI — catches swapped ADDR defines cheaply.

## Code review red flags

- `GPIO` bit-bang I²C at 400 kHz without checking stretch support
- No timeout on `while (!(I2C_ISR & BUSY))`
- `memcpy` into I²C TX buffer while DMA still enabled
- Scanner only at boot — intermittent loose connector never found

## When a logic analyzer beats printf

- First bring-up of a new sensor
- "Works once then hangs" — capture STOP condition and bus release
- Suspected dual-address clash (two ACKs — should not happen; indicates wiring error)

Keep saleae/logic settings: 1 M samples/s minimum for 400 kHz, trigger on SDA falling edge while SCL high (START).
