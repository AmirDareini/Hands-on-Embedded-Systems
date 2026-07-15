#!/usr/bin/env python
"""
High-level interface for ST SMS/STS servos (ST3215, ST3020, ST3025, ...).

Wraps the patterns from the sample scripts: ping, position mode, wheel mode,
WritePosEx, and WriteSpec.
"""

from __future__ import annotations

from enum import IntEnum
from typing import Tuple, Union

from low_level_driver.scservo_sdk import (
    COMM_SUCCESS,
    PortHandler,
    SMS_STS_MODE,
    sms_sts,
)


class RotationDirection(IntEnum):
    """Rotation direction for wheel (continuous) mode."""

    CCW = -1
    CW = 1


class ControlMode(IntEnum):
    POSITION = 0
    WHEEL = 1


class ServoMotorError(RuntimeError):
    """Raised when a servo command fails."""


class ServoMotor:
    """
    ST servo motor interface.

    Typical usage::

        motor = ServoMotor("COM5", servo_id=1)
        motor.connect()
        motor.set_position_mode()
        motor.move(speed=2400, position=2048, rotation_direction=RotationDirection.CW)
        motor.stop()
        motor.disconnect()
    """

    DEFAULT_BAUDRATE = 1_000_000
    DEFAULT_ACCELERATION = 50
    POSITION_MIN = 0
    POSITION_MAX = 100000

    def __init__(
        self,
        device_name: str,
        servo_id: int = 1,
        baudrate: int = DEFAULT_BAUDRATE,
        acceleration: int = DEFAULT_ACCELERATION,
    ) -> None:
        self.device_name = device_name
        self.servo_id = servo_id
        self.baudrate = baudrate
        self.acceleration = acceleration

        self._port_handler = PortHandler(device_name)
        self._packet_handler = sms_sts(self._port_handler)
        self._connected = False
        self._mode = ControlMode.POSITION
        self._last_position = 0

    def connect(self) -> int:
        """
        Open the serial port, set baud rate, and ping the servo.

        Returns the servo model number reported by ping.
        """
        if not self._port_handler.openPort():
            raise ServoMotorError(f"Failed to open port {self.device_name}")

        if not self._port_handler.setBaudRate(self.baudrate):
            self._port_handler.closePort()
            raise ServoMotorError(f"Failed to set baud rate {self.baudrate}")

        self._connected = True
        return self.ping()

    def disconnect(self) -> None:
        if self._connected:
            self._port_handler.closePort()
            self._connected = False

    def __enter__(self) -> "ServoMotor":
        self.connect()
        return self

    def __exit__(self, exc_type, exc, tb) -> None:
        self.disconnect()

    def ping(self) -> int:
        """Ping the servo and return its model number."""
        self._require_connected()
        model_number, comm_result, error = self._packet_handler.ping(self.servo_id)
        self._check_result(comm_result, error)
        return model_number

    def set_position_mode(self) -> None:
        """Switch to position control mode (SMS_STS_MODE = 0)."""
        self._set_mode(ControlMode.POSITION)

    def set_wheel_mode(self) -> None:
        """Switch to continuous wheel mode (SMS_STS_MODE = 1)."""
        self._set_mode(ControlMode.WHEEL)

    def stop(self) -> None:
        """Stop motion immediately."""
        self._require_connected()
        if self._mode == ControlMode.WHEEL:
            comm_result, error = self._packet_handler.WriteSpec(
                self.servo_id, 0, self.acceleration)
        else:
            comm_result, error = self._packet_handler.WritePosEx(
                self.servo_id,
                self._last_position,
                0,
                self.acceleration,
            )
        self._check_result(comm_result, error)

    def move(
        self,
        speed: int,
        position: int,
        rotation_direction: Union[RotationDirection, int] = RotationDirection.CW,
    ) -> None:
        """
        Start motion.

        Position mode (default):
          Moves to ``position`` (0-4095) at ``speed``. ``rotation_direction`` is ignored.

        Wheel mode:
          Rotates continuously at ``speed`` in ``rotation_direction``.
          ``position`` is ignored.
        """
        self._require_connected()
        direction = RotationDirection(rotation_direction)

        if self._mode == ControlMode.WHEEL:
            signed_speed = abs(speed) * int(direction)
            comm_result, error = self._packet_handler.WriteSpec(
                self.servo_id,
                signed_speed,
                self.acceleration,
            )
        else:
            if not self.POSITION_MIN <= position <= self.POSITION_MAX:
                raise ValueError(
                    f"position must be between {self.POSITION_MIN} and "
                    f"{self.POSITION_MAX}, got {position}")
            self._last_position = position
            comm_result, error = self._packet_handler.WritePosEx(
                self.servo_id,
                position,
                abs(speed),
                self.acceleration,
            )

        self._check_result(comm_result, error)

    def read_position_and_speed(self) -> Tuple[int, int]:
        """Read present position and speed."""
        self._require_connected()
        position, speed, comm_result, error = self._packet_handler.ReadPosSpeed(
            self.servo_id)
        self._check_result(comm_result, error)
        self._last_position = position
        return position, speed

    def _set_mode(self, mode: ControlMode) -> None:
        self._require_connected()
        if mode == ControlMode.WHEEL:
            comm_result, error = self._packet_handler.WheelMode(self.servo_id)
        else:
            comm_result, error = self._packet_handler.write1ByteTxRx(
                self.servo_id, SMS_STS_MODE, ControlMode.POSITION)
        self._check_result(comm_result, error)
        self._mode = mode

    def _require_connected(self) -> None:
        if not self._connected:
            raise ServoMotorError("Not connected. Call connect() first.")

    def _check_result(self, comm_result: int, error: int) -> None:
        if comm_result != COMM_SUCCESS:
            message = self._packet_handler.getTxRxResult(comm_result)
            raise ServoMotorError(message)
        if error != 0:
            message = self._packet_handler.getRxPacketError(error)
            raise ServoMotorError(message)
