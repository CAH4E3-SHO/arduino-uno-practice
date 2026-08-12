# RFID Access Control

An MFRC522 RFID reader registers the first card it sees as "authorized."
Every subsequent scan of that card toggles a relay, which can switch an
external device (lock, lamp, etc.). Any other card is rejected.

## Hardware

- Arduino Uno
- MFRC522 RFID reader module
- 1-channel relay module
- RFID card/keyfob

## Wiring

| Signal (MFRC522) | Pin |
| ----------------- | --- |
| SDA / SS           | 10  |
| SCK                | 13  |
| MOSI               | 11  |
| MISO               | 12  |
| RST                | 9   |
| 3.3V / GND         | 3.3V / GND |

| Signal (Relay) | Pin |
| --------------- | --- |
| IN               | 7   |

![RFID reader wiring](./assets/wiring-rfid-reader.png)
![Relay wiring](./assets/wiring-relay.png)

## Behavior

1. First card scanned is stored as `authorizedUID` and no relay action is taken.
2. Scanning the same card again toggles the relay (`relayOn`/`relayOff`), printed to Serial.
3. Any other UID is logged as `"Wrong card!"` and ignored.

The relay module used here is **active-LOW** (`LOW` = energized), which the
code accounts for explicitly — worth double-checking on your own board, since
this varies between relay module brands.

## Note

The MOSI/MISO lines are easy to swap by mistake on the MFRC522 breakout —
if the reader isn't detecting cards, that's the first thing to check.

## Demo

![NFC Reader](./assets/NFC-reader.gif)
