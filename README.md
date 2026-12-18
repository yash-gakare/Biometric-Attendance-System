# Simple Biometric Access Control (Arduino Uno, Wokwi)

Fingerprint-style access control with a user database and real-time logging, simulated in [Wokwi](https://wokwi.com).

> Wokwi has no fingerprint-scanner part, so the sensor is emulated with push buttons. Each button is one finger.

**Wokwi project link:** `<paste your link here>`

## Components

| Qty | Component | Purpose |
|---|---|---|
| 1 | Arduino Uno | Controller |
| 3 | Push buttons | Emulated fingers: User 1, User 2, Unknown |
| 1 | 16x2 LCD (I2C, address 0x27) | Shows the result |
| 1 | Green LED + 220 ohm | Access granted |
| 1 | Red LED + 220 ohm | Access denied |

## Connections

| Arduino pin | Connects to |
|---|---|
| D2 | Button "Finger 1" (other leg to GND) |
| D3 | Button "Finger 2" (other leg to GND) |
| D4 | Button "Unknown" (other leg to GND) |
| D7 | 220 ohm, then green LED anode (cathode to GND) |
| D8 | 220 ohm, then red LED anode (cathode to GND) |
| A4 | LCD SDA |
| A5 | LCD SCL |
| 5V, GND | LCD VCC, GND |

![Circuit](docs/circuit.png)

## How it works

1. A finger button is pressed (emulated sensor).
2. Fingers 1 and 2 are registered users. The program shows `ACCESS GRANTED`, lights the green LED and adds 1 to that user's access count in EEPROM (the database).
3. The unknown finger shows `ACCESS DENIED` and lights the red LED.
4. Every event is printed live to the Serial Monitor, for example `12 s | GRANTED | user 1 | total accesses 3`.

## Run in Wokwi

1. New **Arduino Uno** project on wokwi.com.
2. Paste `sketch.ino`, `diagram.json` and `libraries.txt` into the tabs of the same names.
3. Click **Start**. Keys **1, 2, 3** press the three buttons.

## Test results

| # | Input | Expected | Observed |
|---|---|---|---|
| 1 | Start | LCD `Place finger...` | |
| 2 | Finger 1 | `ACCESS GRANTED User 1`, green LED, log line | |
| 3 | Finger 2 | `ACCESS GRANTED User 2`, green LED | |
| 4 | Finger 1 again | Total accesses goes up by 1 | |
| 5 | Unknown | `ACCESS DENIED`, red LED | |

Sample log (paste yours):

```
Biometric system started
3 s | GRANTED | user 1 | total accesses 1
8 s | DENIED | user 0 | total accesses 0
```

## Real hardware

Replace `scanFinger()` with the Adafruit_Fingerprint library on an R307 sensor (`fingerFastSearch()` returns the matched ID).

## Files

`sketch.ino`, `diagram.json`, `libraries.txt`, `README.md`, `docs/` (screenshots, video)
