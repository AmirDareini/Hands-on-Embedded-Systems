# ServoDriver_RSBL (Python)

# 85kg.cm RSBL85-12 / RSBL85-24 Servo Motor provided by Waveshare Company (https://www.waveshare.com/rsbl85-12.htm?srsltid=AfmBOoryzmTkO6DC09PgZjzgEWZRcEsq7twrJgjmXqZwSsR7wr3C9_ie)

![RSBL85-12 / RSBL85-24 Servo Motor](RSBL85-12-24-details-2-1.jpg)

Python package for controlling Feetech / ST SMS–STS serial bus servos (e.g. ST3215, ST3020, ST3025) over USB-UART.

## Layout

```
main.py                 # CLI entry: UI or demo
controller/             # PyQt5 UI wiring
model/                  # ServoMotor API + rotation tracking
view/                   # PyQt5 window
low_level_driver/
  scservo_sdk/          # Vendor serial protocol SDK
  sms_sts/              # Vendor sample scripts (STS/SMS)
  scscl/                # Vendor sample scripts (SCSCL)
STservo_sdk/            # Alternate vendor SDK copy (unused by app)
requirements.txt
```

## Setup

Requires Python 3.10+ and a serial adapter connected to the servo bus.

```bash
cd STServo_Python/ServoDriver_RSBL
python -m venv .venv

# Windows
.venv\Scripts\activate
# Linux / macOS
source .venv/bin/activate

pip install -r requirements.txt
```

## Run

From this directory (so `model`, `view`, and `low_level_driver` resolve):

```bash
# GUI
python main.py ui

# CLI position demo
python main.py demo --port COM5

# CLI wheel (continuous) demo
python main.py demo --port COM5 --mode wheel --speed 2400
```

Common options for `demo`: `--servo-id`, `--baudrate` (default `1000000`), `--position`, `--cycles`, `--hold-seconds`.

On Linux/macOS use a device path such as `/dev/ttyUSB0` instead of `COM5`.

## Use as a library

```python
from model import ServoMotor, RotationDirection, ServoMotorError

with ServoMotor("COM5", servo_id=1) as motor:
    motor.set_position_mode()
    motor.move(speed=2400, position=2048, rotation_direction=RotationDirection.CW)
    pos, spd = motor.read_position_and_speed()
    motor.stop()
```

## Vendor samples

Low-level ping / read / write / wheel scripts live under `low_level_driver/sms_sts/` and `low_level_driver/scscl/`. Edit `DEVICENAME` in each script before running, e.g.:

```bash
python low_level_driver/sms_sts/ping.py
```

## Dependencies

| Package   | Purpose                |
|-----------|------------------------|
| pyserial  | Serial I/O             |
| PyQt5     | Optional GUI (`ui`)    |
