# SPI — Real-World Examples

High-speed shift register in products — and typical failure modes.

## Robotics

**IMU (6-axis) on SPI**

- 10+ MHz reads for attitude loop; WHO_AM_I = first boot check.
- **Wrong mode:** init "succeeds" with garbage gyro — robot oscillates.
- **CS glitch:** one extra SCK while CS high resets internal address pointer — intermittent offset.

**High-resolution encoder interfaces**

- Some absolute encoders expose SPI-like synchronous serial — not always standard mode 0.
- **Timing:** minimum CS high time between frames — violating it loses multi-turn count.

**External DAC for motor reference**

- SPI writes set phase current; CS shared with ADC on same bus.
- **Conflict:** assert both CS — ADC read corrupts DAC output for one cycle → audible whine.

---

## IoT

**SPI flash (W25Q, AT25)**

- Bulk read 0x03 at 50+ MHz for OTA firmware pull.
- **Quad SPI:** different command set — still uses CS discipline.
- **Wear:** status register polled via SPI during flash program — blocking main loop without state machine.

**LoRa radio (some modules)**

- Control plane SPI + separate DIO IRQ lines.
- **NSS handling:** radio holds BUSY — polling MISO ready bit before next transfer.

**Secure element (ATECC608)**

- Strict wake/token/timing on CS and SCK — datasheet timing in microseconds.
- **Violation:** device NACKs until power cycle — looks like "dead chip."

---

## Industrial automation

**24-bit PLC analog input module**

- ADS1256-class ADC: continuous conversion stream on SPI + DRDY GPIO interrupt.
- **Dummy bytes:** DRDY low → read 3 data bytes + status; off-by-one dummy loses MSB.
- **Ground:** analog ground separate from digital; SPI return path through plane.

**HMI touch controller**

- SPI config then interrupt for touch events — long CS during config blocks touch IRQ processing if SPI is blocking.

**VFD / servo drive parameter download**

- Some drives expose service port as SPI on internal debug header — proprietary framing.
- **Lesson:** scope before assuming mode 0 flash commands.

---

## Medical devices

**Pulse oximeter ADC front-end**

- SPI reads at 1 kHz sample rate; DRDY synchronized sampling.
- **Risk:** SPI stall during sample window drops samples — detected in signal quality metric.

**Ventilator pressure sensor (digital SPI output)**

- Redundant sensor cross-check; CRC on sensor internal frame before trusting value.
- **Mode mismatch** on replacement sensor revision — FMEA item for configurable mode in NVM.

**Imaging detector readout ASICs**

- Megabit SPI-equivalent chains — not MCU bit-bang territory; but **CS and mode** still appear in bring-up FPGA bridges.

---

## Cross-domain lesson

SPI bugs rarely announce themselves. No framing error bit — you read `0xFF` and blame the sensor.

Bring-up order: **wiring (MOSI/MISO swap)** → **mode** → **CS timing** → **clock speed** → **protocol/dummy cycles** → **application math**.
