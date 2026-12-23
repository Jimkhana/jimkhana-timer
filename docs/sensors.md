# Pinout and sensors

Board: ESP32-C3 SuperMini. Pins are in [`pins.h`](../firmware/include/pins.h), settings in [`config.h`](../firmware/include/config.h).

| Purpose | GPIO |
|---|---|
| Front WS2812B matrix (DIN) | 0 |
| Rear WS2812B matrix (DIN) | 1 |
| Button (to GND) | 4 |
| IR beam, NPN output (black wire) | 5 |
| HC-SR04 ECHO (**through a divider**) | 5 |
| HC-SR04 TRIG | 10 |
| Free | 3, 6, 7, 20, 21 |

Do not use GPIO2, 8, 9 (strapping) and 18, 19 (USB). The 5V pin feeds the matrices, the MT3608 and the ultrasonic sensor.

## IR beam

Builds: `c3-beam` for NO sensors (E3F-R2N1), `c3-beam-nc` for NC (Chux G18-3B2NC). Any retroreflective NPN sensor will do.

| Sensor wire | Connect to |
|---|---|
| brown | +12 V (MT3608 output, set it before connecting) |
| blue | GND |
| black | GPIO5 |

The output is an open collector with the internal pull-up to 3.3 V, so 12 V never reaches the GPIO.

If the timer triggers when the vehicle leaves the gate rather than when it enters, flash the other build.

![IR beam wiring](wiring.svg)

## Ultrasonic (HC-SR04, JSN-SR04T)

Build: `c3-hcsr04`. VCC to 5 V, GND, TRIG to GPIO10, ECHO to GPIO5 through a 1 kΩ / 2 kΩ divider: ECHO is 5 V, the ESP32 takes 3.3 V. The 3.3 V HC-SR04P needs no divider.

It triggers when something is closer than `TRIGGER_CM` (2 m). Keep the far side of the gate beyond that.

![Ultrasonic wiring](wiring-ultrasonic.svg)

## Matrices

The firmware limits the current with `LED_CURRENT_BUDGET_MA` (370 mA). For 3×3 matrices set `LED_MATRIX_PIXELS 9`. If the running red column is horizontal or broken, set `LED_MATRIX_ROTATED 1` or `LED_MATRIX_SERPENTINE 1`.

What the colours mean: [manual.md](manual.md#indication-full-table).

## Adding a sensor

1. Derive a class from `GateSensor` ([`sensor.h`](../firmware/src/sensors/sensor.h)) in `firmware/src/sensors/<name>.cpp`.
2. Add it to `sensor.h`, `factory.cpp` and `config.h` (`SENSOR_<NAME>`, `JK_SENSOR_MODEL`).
3. Add an environment to `platformio.ini`.
