# arduino-uno-practice

A set of small Arduino Uno exercises built around the same starter kit —
each one focused on a different peripheral (motors, sensors, RFID, LED
matrix). Grouped here as one repo since they're variations on one kit
rather than standalone projects.

| # | Module | Peripherals |
|---|--------|--------------|
| 01 | [Stepper Motor + Keypad](./01-stepper-motor-keypad) | 28BYJ-48 stepper, ULN2003 driver, 4x4 keypad |
| 02 | [Ultrasonic-Triggered Servo](./02-ultrasonic-servo) | HC-SR04, SG90 servo |
| 03 | [RFID Access Control](./03-rfid-access-control) | MFRC522, relay module |
| 04 | [LED Matrix + Joystick](./04-led-matrix-joystick) | 8x8 LED matrix (1588AS), joystick (HW-504) |

Each module folder has its own `README.md` with wiring, behavior, and a
`src/main.ino` with the full sketch.

## Hardware

All modules target an **Arduino Uno**. Per-module component lists and
wiring tables are in each module's README.

## Toolchain

Sketches are written for the Arduino IDE / `arduino-cli`, using the
[Keypad](https://github.com/Chris--A/Keypad), [Stepper](https://www.arduino.cc/reference/en/libraries/stepper/),
[Servo](https://www.arduino.cc/reference/en/libraries/servo/), and
[MFRC522](https://github.com/miguelbalboa/rfid) libraries depending on the
module.

## Quick Start

1. Clone repo
2. Open any module folder
3. Copy `src/main.ino` into Arduino IDE or use `arduino-cli` with the sketch file
4. Select **Board: Arduino Uno**, upload
