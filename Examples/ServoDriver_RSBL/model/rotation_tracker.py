#!/usr/bin/env python
"""Track full encoder revolutions from 12-bit position feedback."""

from __future__ import annotations

from model.servo_motor import RotationDirection


class RotationTracker:
    """
    Count full revolutions from a 0-4095 encoder using wrap detection.

    A wrap is counted only when the position delta exceeds half the encoder
    range in the direction opposite to normal motion, which filters noise and
    small jitter near the wrap boundary.
    """

    ENCODER_MAX = 4095
    ENCODER_RANGE = ENCODER_MAX + 1
    WRAP_THRESHOLD = ENCODER_RANGE // 2

    def __init__(self) -> None:
        self.rotation_count = 0
        self._last_position: int | None = None
        self._direction: RotationDirection | None = None

    def reset(self, position: int, direction: RotationDirection) -> None:
        """Reset count and baseline encoder reading for a new run."""
        self.rotation_count = 0
        self._last_position = position
        self._direction = direction

    def update(self, position: int) -> int:
        """
        Process a new encoder sample and return the updated rotation_count.

        CW: increment on 4095 -> 0 wrap.
        CCW: decrement on 0 -> 4095 wrap.
        """
        if self._last_position is None or self._direction is None:
            self._last_position = position
            return self.rotation_count

        delta = position - self._last_position

        if self._direction == RotationDirection.CW:
            if delta < -self.WRAP_THRESHOLD:
                self.rotation_count += 1
        elif delta > self.WRAP_THRESHOLD:
            self.rotation_count -= 1

        self._last_position = position
        return self.rotation_count

    @property
    def absolute_count(self) -> int:
        return abs(self.rotation_count)
