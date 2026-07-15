#!/usr/bin/env python
"""PyQt5 view for interactive ST servo control (UI only)."""

from __future__ import annotations

from typing import Callable, Optional

from PyQt5.QtCore import Qt
from PyQt5.QtWidgets import (
    QComboBox,
    QFormLayout,
    QGroupBox,
    QHBoxLayout,
    QLabel,
    QLineEdit,
    QMainWindow,
    QMessageBox,
    QPushButton,
    QSpinBox,
    QTextEdit,
    QVBoxLayout,
    QWidget,
)

from model import RotationDirection, ServoMotor


class ServoWindow(QMainWindow):
    """Servo control window; delegates actions to callbacks set by the controller."""

    def __init__(self) -> None:
        super().__init__()
        self.setWindowTitle("ST Servo Control")
        self.resize(480, 420)

        self.on_connect: Optional[Callable[[], None]] = None
        self.on_run: Optional[Callable[[], None]] = None
        self.on_stop: Optional[Callable[[], None]] = None
        self.on_read_feedback: Optional[Callable[[], None]] = None
        self.on_close: Optional[Callable[[], None]] = None
        self.on_full_rotations_changed: Optional[Callable[[], None]] = None

        central = QWidget()
        self.setCentralWidget(central)
        root = QVBoxLayout(central)

        connection_box = QGroupBox("Connection")
        connection_form = QFormLayout(connection_box)

        self.com_edit = QLineEdit("COM5")
        self.servo_id_spin = QSpinBox()
        self.servo_id_spin.setRange(1, 253)
        self.servo_id_spin.setValue(1)

        connection_form.addRow("COM port", self.com_edit)
        connection_form.addRow("Servo ID", self.servo_id_spin)

        motion_box = QGroupBox("Motion")
        motion_form = QFormLayout(motion_box)

        self.mode_combo = QComboBox()
        self.mode_combo.addItem("Position", "position")
        self.mode_combo.addItem("Speed (wheel)", "wheel")
        self.mode_combo.currentIndexChanged.connect(self._on_mode_changed)

        self.direction_combo = QComboBox()
        self.direction_combo.addItem("CW", RotationDirection.CW)
        self.direction_combo.addItem("CCW", RotationDirection.CCW)

        self.speed_spin = QSpinBox()
        self.speed_spin.setRange(0, 10000)
        self.speed_spin.setValue(2400)

        self.acceleration_spin = QSpinBox()
        self.acceleration_spin.setRange(0, 254)
        self.acceleration_spin.setValue(ServoMotor.DEFAULT_ACCELERATION)

        self.position_spin = QSpinBox()
        self.position_spin.setRange(ServoMotor.POSITION_MIN, ServoMotor.POSITION_MAX)
        self.position_spin.setValue(2048)

        self.full_rotations_spin = QSpinBox()
        self.full_rotations_spin.setRange(0, 9999)
        self.full_rotations_spin.setValue(0)
        self.full_rotations_spin.setSpecialValueText("Continuous")
        self.full_rotations_spin.valueChanged.connect(self._handle_full_rotations_changed)

        self.rotation_count_label = QLabel("Rotations: —")
        self.rotation_count_label.setAlignment(Qt.AlignCenter)

        motion_form.addRow("Mode", self.mode_combo)
        motion_form.addRow("Direction", self.direction_combo)
        motion_form.addRow("Speed", self.speed_spin)
        motion_form.addRow("Acceleration", self.acceleration_spin)
        motion_form.addRow("Position", self.position_spin)
        motion_form.addRow("Full Rotations", self.full_rotations_spin)
        motion_form.addRow("", self.rotation_count_label)

        button_row = QHBoxLayout()
        self.connect_btn = QPushButton("Connect")
        self.run_btn = QPushButton("Run")
        self.stop_btn = QPushButton("Stop")
        self.read_btn = QPushButton("Read feedback")

        self.connect_btn.clicked.connect(self._handle_connect)
        self.run_btn.clicked.connect(self._handle_run)
        self.stop_btn.clicked.connect(self._handle_stop)
        self.read_btn.clicked.connect(self._handle_read_feedback)

        button_row.addWidget(self.connect_btn)
        button_row.addWidget(self.run_btn)
        button_row.addWidget(self.stop_btn)
        button_row.addWidget(self.read_btn)

        self.status_label = QLabel("Disconnected")
        self.status_label.setAlignment(Qt.AlignCenter)

        self.log = QTextEdit()
        self.log.setReadOnly(True)

        root.addWidget(connection_box)
        root.addWidget(motion_box)
        root.addLayout(button_row)
        root.addWidget(self.status_label)
        root.addWidget(self.log)

        self.set_connected(False)
        self._on_mode_changed()

    @property
    def is_connected(self) -> bool:
        return self.connect_btn.text() == "Disconnect"

    @property
    def com_port(self) -> str:
        return self.com_edit.text().strip()

    @property
    def servo_id(self) -> int:
        return self.servo_id_spin.value()

    @property
    def mode(self) -> str:
        return self.mode_combo.currentData()

    @property
    def speed(self) -> int:
        return self.speed_spin.value()

    @property
    def acceleration(self) -> int:
        return self.acceleration_spin.value()

    @property
    def position(self) -> int:
        return self.position_spin.value()

    @property
    def direction(self) -> RotationDirection:
        return self.direction_combo.currentData()

    @property
    def full_rotations(self) -> int:
        return self.full_rotations_spin.value()

    def set_connected(self, connected: bool) -> None:
        self.connect_btn.setText("Disconnect" if connected else "Connect")
        self.com_edit.setEnabled(not connected)
        self.servo_id_spin.setEnabled(not connected)
        self.run_btn.setEnabled(connected)
        self.stop_btn.setEnabled(connected)
        self.read_btn.setEnabled(connected)
        self.status_label.setText("Connected" if connected else "Disconnected")

    def append_log(self, message: str) -> None:
        self.log.append(message)

    def show_warning(self, title: str, message: str) -> None:
        QMessageBox.warning(self, title, message)

    def show_error(self, title: str, message: str) -> None:
        QMessageBox.critical(self, title, message)

    def set_rotation_count(self, current: int, target: int) -> None:
        self.rotation_count_label.setText(f"Rotations: {current} / {target}")

    def clear_rotation_count(self) -> None:
        self.rotation_count_label.setText("Rotations: —")

    def _on_mode_changed(self) -> None:
        is_wheel = self.mode_combo.currentData() == "wheel"
        self.position_spin.setEnabled(not is_wheel)
        self.direction_combo.setEnabled(is_wheel)
        self.full_rotations_spin.setEnabled(is_wheel)
        self.rotation_count_label.setVisible(is_wheel)
        if not is_wheel:
            self.clear_rotation_count()

    def _handle_connect(self) -> None:
        if self.on_connect is not None:
            self.on_connect()

    def _handle_run(self) -> None:
        if self.on_run is not None:
            self.on_run()

    def _handle_stop(self) -> None:
        if self.on_stop is not None:
            self.on_stop()

    def _handle_read_feedback(self) -> None:
        if self.on_read_feedback is not None:
            self.on_read_feedback()

    def _handle_full_rotations_changed(self) -> None:
        if self.on_full_rotations_changed is not None:
            self.on_full_rotations_changed()

    def closeEvent(self, event) -> None:
        if self.on_close is not None:
            self.on_close()
        super().closeEvent(event)
