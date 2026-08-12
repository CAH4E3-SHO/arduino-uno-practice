# LED Matrix + Joystick Control

A single lit pixel is moved around an 8x8 LED dot matrix using an analog
joystick, with the matrix cleared and redrawn on every loop tick to keep the
dot flicker-free.

## Hardware

- Arduino Uno
- 8x8 LED dot matrix (1588AS)
- Analog joystick module (HW-504)

## Wiring

| Matrix row | 1  | 2  | 3 | 4  | 5 | 6 | 7 | 8  |
| ---------- | -- | -- | - | -- | - | - | - | -- |
| Pin        | 13 | A3 | 9 | 10 | 2 | 8 | 3 | 6  |

| Matrix col | 1  | 2 | 3 | 4  | 5 | 6  | 7  | 8  |
| ---------- | -- | - | - | -- | - | -- | -- | -- |
| Pin        | A2 | 4 | 5 | 12 | 7 | 11 | A4 | A5 |

| Joystick | Pin |
| -------- | --- |
| VRx      | A1  |
| VRy      | A0  |

![Matrix pin diagram](./assets/pin-diagram.png)
![Wiring diagram](./assets/wiring-diagram.png)

## Behavior

- Joystick deflection on either axis moves the dot one cell per tick (with a
  150 ms debounce between moves) and clamps at the matrix edges.
- Every loop iteration re-draws the dot from scratch: all 16 row/col pins are
  set to `INPUT` (Hi-Z, all LEDs off) before the current row/col pair is
  driven — this is what prevents ghosting from the previously lit LED.

## Note

The row/col pin mapping doesn't follow the matrix's printed pin order — it
was worked out empirically. Double-check against your specific matrix if you
reuse this wiring.

## Demo

![MatrixAndJoystick](./assets/MatrixAndJoystick.gif)
