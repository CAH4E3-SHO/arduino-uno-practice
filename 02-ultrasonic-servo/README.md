# Ultrasonic-Triggered Servo Sweep

An HC-SR04 ultrasonic sensor continuously measures distance to an object.
While the object is closer than 20 cm, an SG90 servo sweeps back and forth
across its 0°-180° range; once the object leaves range, the servo freezes
in its current position.

## Hardware

- Arduino Uno
- HC-SR04 ultrasonic distance sensor
- SG90 micro servo

## Wiring

| Signal    | Pin |
| --------- | --- |
| TRIG      | 4   |
| ECHO      | 5   |
| Servo PWM | 3   |

![Wiring diagram](./assets/wiring-diagram.png)
![Assembled setup](./assets/photo.png)

## Behavior

- Distance is sampled every loop iteration via `pulseIn` on the echo pin.
- When distance < 20 cm, the servo advances one degree per tick and bounces
  direction at the 0° and 180° limits — giving a continuous sweep motion
  while an object stays in range.
- When nothing is detected within range, the servo holds its last position.

## Demo

![Sensor](./assets/sensor.gif)
