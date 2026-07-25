# I2C — Real-World Examples

Where I²C actually shows up in products — and what breaks.

## Robotics

**IMU + lidar temperature + PMIC on one bus**

- Typical addresses: IMU `0x68`, temp `0x48`, PMIC `0x34`.
- **Common bug:** IMU driver runs at 400 kHz; EEPROM on same bus needs 100 kHz — set bus clock per transaction or split buses.
- **Debug story:** Arm vibration caused intermittent NACK — ADDR strap microphonic on cheap module; replaced with soldered strap.

**Gripper force sensor (I²C ADC)**

- 12-bit reads at 100 Hz. Missing repeated START after pointer write → frozen readings that looked "almost right."
- **Lesson:** Compare your transaction to the logic analyzer capture in the sensor app note.

**Motor driver diagnostic port**

- Some smart drivers expose status over I²C. Open-drain fault line shared with enable — wrong GPIO mode killed two drivers before we scoped SDA.

---

## Industrial automation

**PLC expansion modules**

- Modbus is common at the field level; **on-module** calibration EEPROMs often use I²C inside the rack.
- Long cable + wrong pull-up → morning shift "all sensors offline" until bus capacitance measured.

**HMI touch controller**

- Cap-touch IC on I²C. ESD strike damaged pull-ups only — MCU looked fine, bus never rose above 1 V.

**VFD parameter backup**

- Technician laptop adapter bit-bangs I²C to energy meter — no stretch support, random NACK on cold boot.

---

## IoT / consumer edge

**Environmental gateway**

- BME280 + CCS811 + RTC. Address clash when two boards stacked with default straps — scan showed one device, driver init order masked the bug for days.

**Smart lock battery gauge**

- SMBus PEC required; plain `i2c_read` returned plausible garbage SOC until PEC check added.

**Camera module EEPROM**

- Lens calibration in I²C EEPROM — production programmed once; field firmware must not write or lock bits trip.

---

## Medical devices

**Pulse oximeter auxiliary sensor**

- SpO₂ module on isolated I²C through digital isolator — propagation delay ate setup time; had to drop to 100 kHz for IEC 60601-1 review evidence.

**Infusion pump pressure sensor**

- 7-bit address in risk file matched schematic rev C; rev D PCB swapped ADDR pin — address NACK caught in FAT if scanner in self-test.

**Therapy device temperature monitor**

- LM75-style read every 500 ms. Watchdog fired when I²C ISR blocked behind long SPI DMA — temp read starved, false overtemperature alarm.

---

## What senior engineers check first

1. Pull-ups present and sized for trace length?
2. 7-bit address matches **this** PCB revision?
3. First byte on wire = `(addr << 1) | R/W` understood by whole team?
4. STOP issued — bus actually idle before next START?
5. Scope capture matches datasheet timing figure **exactly** for one good and one bad unit?

See `engineering_notes.md` for bench habits before hardware.
