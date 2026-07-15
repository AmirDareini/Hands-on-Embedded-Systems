#!/usr/bin/env python
"""Controller for servo UI: connects ServoWindow to ServoMotor model."""

from __future__ import annotations

from PyQt5.QtCore import QTimer

from model import RotationDirection, RotationTracker, ServoMotor, ServoMotorError
from view import ServoWindow


class ServoController:
    """Wires view callbacks to model operations."""

    _POLL_INTERVAL_MS = 1

    def __init__(self, view: ServoWindow) -> None:
        self._view = view
        self._motor: ServoMotor | None = None
        self._rotation_tracker = RotationTracker()
        self._tracking_rotations = False
        self._rotation_target = 0

        self._poll_timer = QTimer()
        self._poll_timer.timeout.connect(self._poll_encoder)

        view.on_connect = self.toggle_connection
        view.on_run = self.run_motor
        view.on_stop = self.stop_motor
        view.on_read_feedback = self.read_feedback
        view.on_close = self.disconnect
        view.on_full_rotations_changed = self._on_full_rotations_changed

    def toggle_connection(self) -> None:
        if self._motor is not None:
            self.disconnect()
            return

        port = self._view.com_port
        if not port:
            self._view.show_warning("Connection", "Enter a COM port.")
            return

        try:
            motor = ServoMotor(port, servo_id=self._view.servo_id)
            model = motor.connect()
            self._motor = motor
            self._view.set_connected(True)
            self._view.append_log(
                f"Connected on {port}, servo id={self._view.servo_id}, model={model}"
            )
        except ServoMotorError as exc:
            self._view.show_error("Connection failed", str(exc))

    def disconnect(self) -> None:
        if self._motor is None:
            return

        self._stop_rotation_tracking()

        try:
            self._motor.stop()
        except ServoMotorError as exc:
            self._view.append_log(f"Stop on disconnect failed: {exc}")

        self._motor.disconnect()
        self._motor = None
        self._view.set_connected(False)
        self._view.clear_rotation_count()
        self._view.append_log("Disconnected")

    def run_motor(self) -> None:
        if self._motor is None:
            return

        speed = self._view.speed
        acceleration = self._view.acceleration
        position = self._view.position
        direction = self._view.direction
        mode = self._view.mode

        try:
            self._apply_mode()
            self._motor.acceleration = acceleration

            if mode == "wheel" and self._view.full_rotations > 0:
                self._start_rotation_tracking(direction)
            else:
                self._stop_rotation_tracking()

            self._motor.move(speed, position, direction)
            if mode == "wheel":
                rotations = self._view.full_rotations
                if rotations > 0:
                    self._view.append_log(
                        f"Run: speed={speed}, acceleration={acceleration}, "
                        f"direction={direction.name}, full_rotations={rotations}"
                    )
                else:
                    self._view.append_log(
                        f"Run: speed={speed}, acceleration={acceleration}, "
                        f"direction={direction.name}"
                    )
            else:
                self._view.append_log(
                    f"Run: speed={speed}, acceleration={acceleration}, "
                    f"position={position}"
                )
        except (ServoMotorError, ValueError) as exc:
            self._stop_rotation_tracking()
            self._view.show_error("Run failed", str(exc))

    def stop_motor(self) -> None:
        if self._motor is None:
            return

        self._stop_rotation_tracking()

        try:
            self._motor.acceleration = self._view.acceleration
            self._motor.stop()
            self._view.append_log("Stop sent")
        except ServoMotorError as exc:
            self._view.show_error("Stop failed", str(exc))

    def read_feedback(self) -> None:
        if self._motor is None:
            return

        try:
            position, speed = self._motor.read_position_and_speed()
            self._view.append_log(f"Feedback: position={position}, speed={speed}")
        except ServoMotorError as exc:
            self._view.show_error("Read failed", str(exc))

    def _apply_mode(self) -> None:
        if self._motor is None:
            return

        if self._view.mode == "wheel":
            self._motor.set_wheel_mode()
            self._view.append_log("Mode set to speed (wheel)")
        else:
            self._motor.set_position_mode()
            self._view.append_log("Mode set to position")

    def _start_rotation_tracking(self, direction: RotationDirection) -> None:
        if self._motor is None:
            return

        self._stop_rotation_tracking()
        self._rotation_target = self._view.full_rotations

        position, _ = self._motor.read_position_and_speed()
        self._rotation_tracker.reset(position, direction)
        self._view.set_rotation_count(0, self._rotation_target)
        self._tracking_rotations = True
        self._poll_timer.start(self._POLL_INTERVAL_MS)

    def _stop_rotation_tracking(self) -> None:
        self._tracking_rotations = False
        self._poll_timer.stop()

    def _on_full_rotations_changed(self) -> None:
        if not self._tracking_rotations or self._motor is None:
            return

        self._rotation_target = self._view.full_rotations
        position, _ = self._motor.read_position_and_speed()
        self._rotation_tracker.reset(position, self._view.direction)
        self._view.set_rotation_count(0, self._rotation_target)
        self._view.append_log(f"Full rotations target changed to {self._rotation_target}")

    def _poll_encoder(self) -> None:
        if not self._tracking_rotations or self._motor is None:
            return

        try:
            position, _ = self._motor.read_position_and_speed()
        except ServoMotorError as exc:
            self._stop_rotation_tracking()
            self._view.show_error("Encoder read failed", str(exc))
            return

        count = self._rotation_tracker.update(position)
        self._view.set_rotation_count(self._rotation_tracker.absolute_count, self._rotation_target)

        if self._rotation_tracker.absolute_count >= self._rotation_target:
            self._complete_rotation_run()

    def _complete_rotation_run(self) -> None:
        self._stop_rotation_tracking()
        target = self._rotation_target
        try:
            self._motor.acceleration = self._view.acceleration
            self._motor.stop()
            self._view.append_log(
                f"Completed {target} full rotation(s); motor stopped"
            )
        except ServoMotorError as exc:
            self._view.show_error("Stop failed", str(exc))
