# Adaptive Smart Street Lighting System

A standalone street-light controller built on Arduino Uno. The light switches off in daylight, dims to 25% at night, and goes to full brightness when motion is detected, then returns to dim after a 10 s hold.

Built with Rupendar Singh.

## Features
- Three-state machine: `DAY`, `NIGHT_DIM`, `NIGHT_FULL`
- Hysteresis thresholds (300 / 400 ADC counts) and 8-sample averaging to prevent flicker at dusk and dawn
- Non-blocking firmware using `millis()` timing
- 60 s PIR warm-up lockout and smooth PWM fades
- MOSFET gate drive with a pull-down resistor so the LEDs stay off during reset

## Hardware
| Component | Purpose |
|---|---|
| Arduino Uno | Controller |
| LDR + voltage divider | Ambient light sensing |
| PIR HC-SR501 | Motion detection |
| IRLZ44N MOSFET | LED load switching (PWM) |
| LED strip/array | Street-light load |

## Testing
Control logic was verified by compiling the firmware on a PC with mocked sensor inputs (`tests/mock_sensor_test.cpp`).

The energy saving of about 67.5% is a calculation for an assumed usage profile ([e.g. 10 night hours, motion 10% of the time]), not a measured result.

## Status
- [x] Firmware complete
- [x] Logic verified with mocked inputs
- [ ] Bench measurements in progress
- [ ] LDR threshold calibration in progress

## Repository structure
```
firmware/   Arduino sketch
tests/      PC-based mock sensor test
docs/       Circuit diagram and photos
```

## How to run
1. Open `firmware/street_light.ino` in Arduino IDE
2. Select **Arduino Uno** and the correct port
3. Wire as shown in `docs/circuit.png` and upload

## Author
Pritam Saini, ECE student, UIET Panjab University
[LinkedIn](https://www.linkedin.com/in/pritam-saini-6b4292282)
