# UART — Real-World Examples

Where async serial actually runs — and what fails in the field.

## Robotics

**Motor drive configuration (RS-232/TTL)**

- Warehouse AMRs talk to traction drives at 115200 8N1 for torque/speed limits.
- **Common bug:** drive defaults 19200 after factory reset; firmware hardcodes 115200 — robot twitches once then faults.
- **Debug:** scope TX during boot; confirm echo from drive within 100 ms.

**Lidar / depth camera**

- Some units stream binary UART frames at 460800+.
- **Ring buffer mandatory:** scan packets arrive back-to-back while main loop does SLAM.
- **Duplex:** configuration commands on same port — pause TX stream before sending config (protocol-specific).

**RC receiver SBUS / CRSF**

- Inverted UART at 100000 or 420000 baud — not standard TTL polarity.
- Wrong UART polarity setting = dead channels — logic analyzer shows inverted idle.

---

## IoT

**Cellular modem (AT commands)**

- `AT+CREG?`, `AT+TCPOPEN=` on UART — multi-second responses.
- **Never block watchdog** waiting for `OK` — state machine with timeouts.
- **Overflow:** `+IPD` data bursts when MQTT publishes faster than application reads.

**Wi-Fi coprocessor (ESP8266/ESP32 AT)**

- Same UART used for flash programming and runtime — boot strap pins matter.
- **Flow control:** ESP modules often need RTS wired on high-throughput builds.

**GPS / GNSS**

- NMEA at 9600 default; u-blox binary UBX for high rate.
- **Checksum:** `$...*HH` XOR — corrupted baud shows as `$?` soup before checksum fail count rises.

---

## Industrial automation

**Modbus RTU on RS-485**

- Half duplex, DE/RE GPIO, 8E1 common, CRC-16 on every frame.
- **Timing:** 3.5 character silence between frames — UART idle-line detection or timer.
- **Collision:** two masters transmit — garbage until watchdog resets bus.

**HMI panels**

- Legacy 9600 serial to VFDs and temperature controllers.
- **Ground loops:** opto-isolated USB adapters in noisy cabinets.

**Barcode / RFID scanners**

- USB in office; RS-232 in plant floor — wedge keyboard emulation vs raw UART parsing.

---

## Medical devices

**Infusion pump drug library update**

- Service UART behind sealed port — proprietary framing + CRC, not plain text.
- **Risk control:** authenticated session before write commands; timeout on partial frames.

**Patient monitor auxiliary modules**

- SpO₂ probe modules often UART — hot-plug detect separate from data lines.
- **Latency:** alarm paths must not share buffer with verbose debug stream.

**Lab analyzer host link**

- ASTM-style records over serial — record boundaries are `\r` sensitive.
- **Parity 7E1** still appears on older equipment — mismatch garbles patient IDs.

---

## Cross-domain lesson

UART failures look like software bugs but often are **electrical** (ground, level, EMI) or **timing** (baud, DE, buffer). The serial terminal lying to you ("it works on my laptop") is the most expensive sentence in bring-up.

Fix order: **ground → levels → baud → flags → protocol → application logic**.
