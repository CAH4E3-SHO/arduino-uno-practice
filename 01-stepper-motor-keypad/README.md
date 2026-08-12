# Stepper Motor + Keypad Control

A 28BYJ-48 stepper motor driven through a ULN2003 driver board, controlled
interactively from a 4x4 matrix keypad.

## Hardware

- Arduino Uno
- 28BYJ-48 stepper motor + ULN2003 driver board
- 4x4 matrix keypad

## Wiring

| Signal          | Pin       |
| --------------- | --------- |
| ULN2003 IN1     | 13        |
| ULN2003 IN2     | 11        |
| ULN2003 IN3     | 12        |
| ULN2003 IN4     | 10        |
| Keypad rows 1-4 | 9, 8, 7, 6|
| Keypad cols 1-4 | 5, 4, 3, 2|

![Wiring diagram](./assets/wiring-diagram.png)
![Assembled setup](./assets/photo.png)

## Behavior

| Key   | Action                                            |
| ----- | -------------------------------------------------- |
| `1`   | Continuous rotation, clockwise                     |
| `2`   | Continuous rotation, counter-clockwise             |
| `0`   | Stop and de-energize the coils                     |
| `A`   | Single nudge, 100 steps forward                    |
| `B`   | Single nudge, 100 steps backward                   |
| `#`   | Exactly one full revolution (2048 steps) forward   |
| `*`   | Exactly one full revolution (2048 steps) backward  |

Coils are de-energized whenever the motor isn't actively stepping, to avoid
unnecessary heat buildup in the windings.

## Demo

![Motor](./assets/Motor.gif)
