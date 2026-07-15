#!/usr/bin/env python
"""
ST Servo Python application entry point.

Examples:
  python main.py ui
  python main.py demo --port COM5
  python main.py demo --port COM5 --mode wheel
"""

from __future__ import annotations

import argparse
import sys
import time

from model import RotationDirection, ServoMotor, ServoMotorError


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="ST servo control application")
    subparsers = parser.add_subparsers(dest="command", required=True)

    ui_parser = subparsers.add_parser("ui", help="Launch PyQt5 control window")
    ui_parser.set_defaults(func=run_ui)

    demo_parser = subparsers.add_parser("demo", help="Run CLI motion demo")
    demo_parser.add_argument(
        "--port",
        default="COM5",
        help="Serial port (e.g. COM5 on Windows, /dev/ttyUSB0 on Linux)",
    )
    demo_parser.add_argument("--servo-id", type=int, default=1, help="Servo bus address")
    demo_parser.add_argument("--baudrate", type=int, default=ServoMotor.DEFAULT_BAUDRATE)
    demo_parser.add_argument("--acceleration", type=int, default=ServoMotor.DEFAULT_ACCELERATION)
    demo_parser.add_argument(
        "--mode",
        choices=("position", "wheel"),
        default="position",
        help="Control mode to exercise",
    )
    demo_parser.add_argument("--speed", type=int, default=2400, help="Move speed")
    demo_parser.add_argument(
        "--position",
        type=int,
        default=0,
        help="Goal position for position mode (0-4095)",
    )
    demo_parser.add_argument(
        "--cycles",
        type=int,
        default=2,
        help="Number of back-and-forth move cycles before stopping",
    )
    demo_parser.add_argument(
        "--hold-seconds",
        type=float,
        default=2.0,
        help="Seconds to wait at each target before the next move",
    )
    demo_parser.set_defaults(func=run_demo)

    return parser.parse_args()


def run_position_demo(motor: ServoMotor, speed: int, hold_seconds: float, cycles: int) -> None:
    motor.set_position_mode()
    targets = [ServoMotor.POSITION_MIN, ServoMotor.POSITION_MAX]

    for cycle in range(cycles):
        for position in targets:
            print(f"Moving to position {position} at speed {speed}")
            motor.move(speed, position, RotationDirection.CW)
            time.sleep(hold_seconds)
            position_now, speed_now = motor.read_position_and_speed()
            print(f"  feedback: position={position_now}, speed={speed_now}")


def run_wheel_demo(motor: ServoMotor, speed: int, hold_seconds: float, cycles: int) -> None:
    motor.set_wheel_mode()
    steps = [
        (speed, RotationDirection.CW, "CW"),
        (0, RotationDirection.CW, "stop"),
        (speed, RotationDirection.CCW, "CCW"),
        (0, RotationDirection.CW, "stop"),
    ]

    for cycle in range(cycles):
        print(f"Wheel cycle {cycle + 1}/{cycles}")
        for step_speed, direction, label in steps:
            print(f"  {label}: speed={step_speed}")
            motor.move(step_speed, 0, direction)
            time.sleep(hold_seconds)
            position_now, speed_now = motor.read_position_and_speed()
            print(f"    feedback: position={position_now}, speed={speed_now}")


def run_demo(args: argparse.Namespace) -> int:
    try:
        with ServoMotor(
            args.port,
            servo_id=args.servo_id,
            baudrate=args.baudrate,
            acceleration=args.acceleration,
        ) as motor:
            model = motor.ping()
            print(f"Connected on {args.port}, servo id={args.servo_id}, model={model}")

            if args.mode == "position":
                run_position_demo(motor, args.speed, args.hold_seconds, args.cycles)
            else:
                run_wheel_demo(motor, args.speed, args.hold_seconds, args.cycles)

            print("Stopping motor")
            motor.stop()

    except ServoMotorError as exc:
        print(f"Servo error: {exc}", file=sys.stderr)
        return 1
    except KeyboardInterrupt:
        print("\nInterrupted")
        return 130

    print("Done")
    return 0


def run_ui(_args: argparse.Namespace) -> int:
    from PyQt5.QtWidgets import QApplication

    from controller import ServoController
    from view import ServoWindow

    app = QApplication(sys.argv)
    window = ServoWindow()
    ServoController(window)
    window.show()
    return app.exec_()


def main() -> int:
    args = parse_args()
    return args.func(args)


if __name__ == "__main__":
    raise SystemExit(main())
