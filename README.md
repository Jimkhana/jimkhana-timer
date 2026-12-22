# Jimkhana

**Open timer for timed runs.** A sensor detects each pass through the timing gate, the device itself measures the time, and a phone receives the events over Bluetooth LE. It works for any run against the clock where something or someone crosses a line: motorcycles, cars, karts, bicycles, running, and so on.

## What is open

| Part | License |
|---|---|
| Firmware (`firmware/`) | MIT |
| Wiring and hardware docs (`docs/`) | MIT |
| Timer enclosure (`hardware/enclosure-slim/`) | CC BY-SA 4.0 ([hardware/LICENSE](hardware/LICENSE)): the ESP32 mount is based on someone else's model under this license, see [Credits](hardware/README.md#credits) |
| Reflector mount (`hardware/Reflector/`) | MIT |
| BLE protocol (`docs/ble-protocol.md`) | MIT, free to use in any app |

The Jimkhana mobile app (video triggered by sensor events, statistics, tracks, leaderboards) is commercial and is not part of this repository. The protocol is open, so anyone can write their own app.

## Hardware

Build it from what you have: the board and the sensor are chosen when the firmware is built. Wiring diagram: [docs/wiring.svg](docs/wiring.svg), pinout and sensors: [docs/sensors.md](docs/sensors.md), parts list for the budget version: [docs/bom.md](docs/bom.md).

- **Controller:** ESP32-C3 SuperMini (BLE 5, no display, the main board) or LilyGO T-Display S3 (the display is not used)
- **Sensor, one of:**
  - retroreflective IR beam with a reflector, NPN output (Chux G18-3B2NC, E3F-R2N1 and similar; NO and NC sensors use different builds). The budget version, recommended
  - Benewake TF-Luna or TFmini Plus lidar (UART)
  - VL53L1X ToF IR distance sensor (I2C)
  - HC-SR04 / JSN-SR04T ultrasonic sensor
- **Power:** a power bank through the board's USB-C port, about 0.5 A for the whole timer; the IR beam also needs an MT3608 5 → 12 V boost converter
- **Indication:** two WS2812B 4×4 matrices, front and rear (green/red)
- **Button:** a short press aborts the run, holding it for 3 s resets BLE
- **Enclosure:** 3D printed; the slim timer enclosure and the reflector mount both go on a tripod. STL models: [hardware/](hardware/)

## Build options

The firmware is the same, the hardware is whatever you have. Below are three levels, from "built from the junk drawer" to "precise and long range". Prices are approximate, AliExpress with delivery to Poland as of December 2026 (details in [docs/bom.md](docs/bom.md)). The enclosure is 3D printed ([hardware/](hardware/)); wires and prototyping boards are not counted.

Common to all levels: ESP32-C3 SuperMini (~8 zł), two WS2812B 4×4 matrices (~12 zł), a button (~5 zł), power from a power bank over USB-C. The base comes to ≈ 25 zł.

### Economy: ultrasonic, ≈ 30–40 zł

| | |
|---|---|
| Sensor | HC-SR04 (~5 zł) or the waterproof JSN-SR04T (~16 zł) |
| Timing accuracy | ~40 ms, up to ±50 ms at the edge of the cone |
| Range | HC-SR04 2–4 m, JSN-SR04T 0.25–4.5 m |
| Indication | WS2812B matrices driven directly from 3.3 V, no level shifter |
| Power | 5 V from USB only, no boost converter needed |
| Build | `pio run -e c3-hcsr04 -t upload` |

**Pros:** the cheapest option, everything runs from 5 V, sits on one side of the gate with nothing needed opposite, not affected by sunlight.

**Cons:** low accuracy (one reading every 40 ms, wide cone); picks up legs, cones and spectators near the gate. ECHO needs a 1 kΩ / 2 kΩ divider. Without a level shifter the matrices run at the edge of their spec, so colour glitches are possible. Good enough for practice, not for competitions.

### Standard: IR beam with a reflector, ≈ 75–105 zł (recommended)

| | |
|---|---|
| Sensor | Retroreflective NPN IR sensor + reflector. For a regular gate: E3F-R2N1 (~32 zł with a reflector) or Chux G18-3B2NC (~70 zł on Allegro, reflector included). For a wide gate: E3Z-B61 (~70 zł) |
| Timing accuracy | ~1 ms (edge interrupt, sensor response time) |
| Range | E3F-R2N1 and G18-3B2NC up to 2 m, E3Z-B61 up to 4 m |
| Indication | WS2812B matrices through a level shifter (BSS138 ~3 zł, or 74AHCT125) |
| Power | 5 V from USB, plus an MT3608 boost converter to 12 V for the sensor (~4–8 zł) |
| Build | `pio run -e c3-beam -t upload` for NO (E3F-R2N1), `c3-beam-nc` for NC (Chux G18-3B2NC) |

**Pros:** high accuracy, the modulated IR beam is almost immune to sunlight, triggers only on what actually blocks the beam. Commercial timing gates use the same principle. The E3Z-B61 covers a gate up to 4 m wide with the same accuracy.

**Cons:** the reflector has to be placed opposite and aligned with the beam. Needs a 12 V boost converter.

### Pro: lidar, ≈ 125–300 zł

The lidar sits on one side of the gate and needs no reflector. There are two options with the same protocol, and the firmware supports both.

| | TF-Luna (cheap) | TFmini Plus (outdoor) |
|---|---|---|
| Sensor price | ~99 zł (Botland) | ~271 zł |
| Full set price with a C3 | ≈ 125 zł | ≈ 300 zł |
| Timing accuracy | ~10 ms (100 readings/s) | ~10 ms (100 readings/s) |
| Range | 0.2–8 m; noticeably less in bright sun and on dark targets | 0.1–12 m; less in bright sun |
| Distance accuracy | ±6 cm up to 3 m, ±2% beyond | ±5 cm up to 5 m, ±1% beyond |
| Protection | none, bare board | IP65 |
| Build | `pio run -e c3-tfluna -t upload` | `pio run -e c3-tfmini -t upload` |

Board: ESP32-C3 SuperMini or LilyGO T-Display S3 (~72 zł, `tdisplay-tfluna` / `tdisplay-tfmini`). Indication: WS2812B matrices through a 74AHCT125. Power: everything from 5 V USB, no boost converter needed.

**Pros:** no reflector, any gate width within range. The TF-Luna costs 2.7 times less than the TFmini Plus at the same reading rate.

**Cons:** less accurate than the IR beam. `TRIGGER_CM` must be set so that the far side of the gate is beyond it. The TF-Luna has no housing and no protection from water or dust: a printed enclosure needs a window for it, and its range drops sharply in sunlight. The TFmini Plus is protected but expensive. The T-Display S3 costs 9 times more than the C3, and the firmware does not use its display yet.

### Other options

| Sensor | Environment | Accuracy | Range | Comment |
|---|---|---|---|---|
| VL53L1X ToF distance sensor (I2C) | `c3-vl53l1x` | ~33 ms | up to 4 m indoors, 1–2 m outdoors in the sun | Cheap and compact, but sunlight interferes a lot |
| E18-D80NK IR sensor (NPN NO, 5 V) | `c3-beam` | ~2 ms | 3–80 cm | No reflector, but the range is too short for most vehicles and sunlight interferes |

## How it works

- **Ready:** front green, rear red (clear to start).
- **App is looking for the rider's plate (group mode):** a red column runs left and right on both matrices.
- **Run in progress:** front red, rear green.
- **Sensor not responding:** both matrices red.
- For 2 s after the finish, triggers are ignored so that a vehicle leaving the gate does not start a new run.
- Time is taken on the device at the moment the sensor triggers. Only events are sent to the phone, so BLE latency does not affect accuracy.

## Flashing from the browser

No PlatformIO and no command line, just Chrome or Edge on a computer:

1. Open **https://install.jimkhana.com/**.
2. Choose the board and the sensor.
3. Connect the board over USB-C (use a data cable), press "Connect and flash" and choose the port.
4. When it reaches 100%, press RESET on the board or reconnect the cable.

If the port is not in the list, hold BOOT, connect USB and release BOOT. Ready-made files named `jimkhana-<board>-<sensor>-<version>.bin` are in the [releases](https://github.com/Jimkhana/jimkhana-timer/releases): each one is written as a whole at address `0x0` (`esptool.py write_flash 0x0 <file>` or [ESP Tool in the browser](https://espressif.github.io/esptool-js/)).

Ready-made firmware uses the default settings from `config.h`: the distance sensor threshold is 3 m for the lidars and 2 m for the VL53L1X and ultrasonic sensors. For the IR beam there are separate builds for NO (`beam`, E3F-R2N1) and NC (`beam-nc`, Chux G18-3B2NC) outputs. If you need a different threshold, build the firmware yourself as described below.

## Building the firmware

You need [PlatformIO](https://platformio.org/).

```bash
cd firmware
pio run -e c3-beam -t upload    # <board>-<sensor>: c3|tdisplay - beam|beam-nc|tfmini|tfluna|vl53l1x|hcsr04
pio device monitor
```

`pio run` without `-e` builds every variant. Besides the usual `firmware.bin`, the build also creates `firmware-merged.bin`: a single file to write at address `0x0`. The sensor, threshold and delays are configured in `firmware/include/config.h`.

## Status

Early stage: a project skeleton. Contributions are welcome through issues and pull requests.

## How firmware is published

GitHub Actions ([`.github/workflows/firmware.yml`](.github/workflows/firmware.yml)) builds every environment in `platformio.ini` on each push to `develop` and `main`; the files can be downloaded from the run page under Artifacts. A push to `main` updates the installer at https://install.jimkhana.com on GitHub Pages, and a `v*` tag (for example `v0.1.0`) also creates a release with the files. The page is built by `tools/make_site.py`: the installer [`web/index.html`](web/index.html) plus the firmware manifests in `firmware/`.


## License

[MIT](LICENSE), except for the timer enclosure in `hardware/enclosure-slim/`, which is under [CC BY-SA 4.0](hardware/LICENSE). Jimkhana is the name of this project; it is not affiliated with the owners of the GYMKHANA trademarks.
