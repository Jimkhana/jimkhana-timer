# Boards and sensors

The firmware is modular: build the timer from what you have, choose the board and the sensor in the configuration, and flash it. The timing logic, indication, button and BLE protocol are the same for every variant. The display is not used, so any of the supported ESP32 boards with BLE will do.

## Choosing a variant

Each PlatformIO environment is one "board + sensor" pair, named `<board>-<sensor>`:

```bash
cd firmware
pio run -e c3-beam -t upload      # ESP32-C3 SuperMini + IR beam
pio run -e c3-tfmini -t upload    # ESP32-C3 SuperMini + TFmini Plus lidar
pio device monitor
```

| Board | Prefix |
|---|---|
| **ESP32-C3 SuperMini** (main) | `c3` |
| LilyGO T-Display S3 (optional, the display is not used) | `tdisplay` |

| Sensor | Suffix | How it detects | Timing accuracy | Distance |
|---|---|---|---|---|
| **Retroreflective IR beam + reflector**, NPN NO output (E3F-R2N1) | `beam` | beam blocked, edge interrupt | ~1 ms (sensor response time) | up to 2 m |
| Same, NPN NC output (Chux G18-3B2NC) | `beam-nc` | same | same | same |
| TFmini Plus lidar | `tfmini` | distance < `TRIGGER_CM` | ~10 ms (100 Hz) | up to 12 m, less in the sun |
| TF-Luna lidar | `tfluna` | distance < `TRIGGER_CM` | ~10 ms (100 Hz) | up to 8 m, noticeably less in the sun |
| VL53L1X ToF IR distance sensor | `vl53l1x` | distance < `TRIGGER_CM` | ~33 ms | up to 4 m indoors, noticeably less outdoors |
| HC-SR04 / JSN-SR04T ultrasonic | `hcsr04` | distance < `TRIGGER_CM` | ~40 ms, wide cone | up to 4 m |

`pio run` without `-e` builds all 12 variants. Thresholds, delays and sensor settings are in [`firmware/include/config.h`](../firmware/include/config.h), pins are in [`firmware/include/pins.h`](../firmware/include/pins.h).

For distance sensors, set `TRIGGER_CM` a little shorter than the distance to the far side of the gate (post, cone, wall), otherwise the far side itself will count as an obstacle.

## Pinout

Almost every sensor has its own pins, so on the ESP32-C3 SuperMini you can wire up the IR beam, UART and I2C at the same time and then simply reflash for another sensor.

| Purpose | ESP32-C3 SuperMini | T-Display S3 |
|---|---|---|
| Front WS2812B matrix (DIN) | GPIO0 | GPIO10 |
| Rear WS2812B matrix (DIN) | GPIO1 | GPIO11 |
| Button (to GND) | GPIO4 | GPIO14 (button on the board) |
| IR beam, NPN output (black wire) | GPIO5 | GPIO16 |
| Lidar: board RX ← lidar TX | GPIO20 | GPIO18 |
| Lidar: board TX → lidar RX | GPIO21 | GPIO17 |
| VL53L1X: SDA | GPIO6 | GPIO43 (Qwiic) |
| VL53L1X: SCL | GPIO7 | GPIO44 (Qwiic) |
| HC-SR04: TRIG | GPIO10 | GPIO17 |
| HC-SR04: ECHO (**through a divider**) | GPIO5 | GPIO18 |

On the C3, do not use GPIO2, 8 or 9 (strapping pins: 8 is the on-board LED, 9 is the BOOT button) or GPIO18/19 (USB).

Power comes from a power bank through the board's USB-C port. The board's 5V pin carries 5 V from USB and feeds the matrices, the MT3608 input (12 V for the IR beam) and the 5 V sensors.

### WS2812B matrices

Two 4×4 matrices, each DIN directly on its own GPIO (diagram: [wiring.svg](wiring.svg)). 3.3 V is borderline for the WS2812B: if the colours glitch, shorten the DIN wire or add a 74AHCT125 level shifter with a 330 Ω resistor in the data line and a 470–1000 µF capacitor on the matrix power supply. Details in [bom.md](bom.md).

The firmware limits brightness itself: only one colour is lit at a time (yellow is mixed at reduced brightness), and the brightness is chosen so that both matrices together draw no more than `LED_CURRENT_BUDGET_MA` (370 mA by default, about 0.5 A for the whole timer). For 3×3 matrices set `LED_MATRIX_PIXELS 9`. If the running red column comes out horizontal or broken, set `LED_MATRIX_ROTATED 1` or `LED_MATRIX_SERPENTINE 1`.

Without a connected phone, timing is off and both matrices blink blue as a whole:

| Both matrices | State |
|---|---|
| double flash every 2 s | pairing mode, no saved phones |
| single flash every 2 s | a phone is saved but not connected |
| three quick blinks | BLE reset (button held for 3 s) |

With a phone connected:

| State | Front | Rear |
|---|---|---|
| Ready, clear to start | green | red |
| The app is looking for the rider's plate (`WAIT` command, group mode); a crossing still starts the run | red column running left and right | same |
| Run in progress | red | green |
| No reflection: the beam has been blocked for longer than `NO_REFLECTION_MS` (2 s, IR beam only); a run in progress is reset (`FINISH RESET`) | yellow | yellow |
| The sensor is not responding, or the IR beam has not seen the reflector since power-on (`ERROR SENSOR`, crossings are not counted) | red | red |

The timer is called `Jimkhana-XXXX` (XXXX is the end of its Bluetooth address). On connection it asks for pairing without a PIN (Just Works) so that it can remember the phone. If the phone disconnects during a run, the run is reset.

### Button

- **Short press:** abort the run and return to the ready state (same as the `RESET` command).
- **3 s hold:** BLE reset. Disconnects the phone and erases the bonds, after which the timer is discoverable again. The matrices blink blue three times, then switch to the double flash (pairing mode).

### Retroreflective IR beam (NPN), recommended

Any retroreflective sensor with a reflector and an NPN (open collector) output will work: Chux G18-3B2NC (NC, 10–30 V), E3F-R2N1 (NO) and similar.

| Sensor wire | Connect to |
|---|---|
| brown | +12 V (output of the MT3608 5 → 12 V, set it before connecting) |
| blue | GND (shared with the board) |
| black (NPN output) | GPIO5 on the C3, GPIO16 on the T-Display |

The pull-up to 3.3 V is internal (`INPUT_PULLUP`). The output is an open collector, so 12 V never reaches the GPIO. The reflector goes opposite, on the other side of the gate.

The output type is set by the build: `*-beam` for NO (E3F-R2N1, the default), `*-beam-nc` for NC (Chux G18-3B2NC); in `config.h` it is `BEAM_OUTPUT`. The type cannot be detected at runtime: without a reflector, an NO sensor looks exactly like an NC one with a clear beam. An NC sensor pulls the line to ground while the beam is clear and releases it when the beam is blocked; NO is the other way round. If the timer triggers when the vehicle leaves the gate rather than when it enters, the wrong type is set. At startup the firmware reports over Serial if the beam is already blocked: this means the beam is not hitting the reflector.

### TFmini Plus or TF-Luna lidar

5 V power, GND, and the lidar's TX and RX as in the table above (lidar TX to board RX). UART at 115200, 3.3 V logic. On the TF-Luna, leave pin 5 (interface select) unconnected or tie it to 3.3 V: if it is shorted to GND, the lidar switches to I2C and the firmware will not see it.

### VL53L1X

3.3 V power, SDA and SCL as in the table above. Off-the-shelf modules usually already have I2C pull-ups.

### HC-SR04 / JSN-SR04T

VCC 5 V, GND, TRIG and ECHO as in the table above, with ECHO through a divider. ECHO on the classic module is 5 V, while ESP32 inputs are rated for 3.3 V. The divider is mandatory, unless you use the 3.3 V HC-SR04P version.

## If the sensor does not respond

If the sensor does not respond at startup (the lidar is silent, the VL53L1X is not found on I2C, the ultrasonic sensor gets no echo), both matrices turn red, `ERROR SENSOR` is sent over BLE, and the firmware retries once a second. As soon as the sensor responds, `READY` is sent.

## Adding your own sensor or board

**Sensor:**

1. Create `firmware/src/sensors/<name>.cpp` with a class derived from `GateSensor` (see [`sensor.h`](../firmware/src/sensors/sensor.h)): `begin()` initialises the hardware, `poll()` returns `true` once for each time the gate is blocked and provides a `micros()` timestamp. For a distance sensor it is enough to pass the readings through `DistanceGate`.
2. Add a `create<Name>()` factory function to `sensor.h` and a branch to `factory.cpp`.
3. Add a `SENSOR_<NAME>` constant to `config.h` and the environments to `platformio.ini`.

**Board:** a `BOARD_<NAME>` constant in `config.h`, a pin block in `pins.h`, a `[board_<name>]` section and the environments in `platformio.ini`.
