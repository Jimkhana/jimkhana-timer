# Jimkhana

**Open timer for timed runs.** A sensor detects each pass through the timing gate, the device itself measures the time, and a phone receives the events over Bluetooth LE. It works for any run against the clock where something or someone crosses a line: motorcycles, cars, karts, bicycles, running, and so on.

## Hardware

You can use different sensors which provide different accuracy.

Common to all builds: ESP32-C3 SuperMini, two WS2812B 4×4 matrices, a button, power from a power bank over USB-C.

- **Controller:** ESP32-C3 SuperMini (BLE 5, no display, the main board)
- **Sensor, one of:**

  | Sensor | Accuracy | Range | Build | Notes |
  |---|---|---|---|---|
  | **IR beam + reflector** (recommended): E3F-R2N1, Chux G18-3B2NC | ~1 ms | 2 m (E3Z-B61: 4 m) | `c3-beam` (NO), `c3-beam-nc` (NC) | Sunlight is fine. Needs a reflector opposite and 12 V (MT3608) |
  | **Ultrasonic**: HC-SR04, JSN-SR04T | ~40 ms | 2–4 m | `c3-hcsr04` | Cheapest, no reflector, 5 V. Wide cone: catches legs and cones. ECHO needs a divider. For practice only |

- **Indication:** two WS2812B 4×4 matrices, front and rear
- **Button:** short press aborts the run, 3 s hold resets BLE
- **Power:** power bank over USB-C, ~0.5 A
- **Enclosure:** 3D printed, models on Thingiverse: [timer](https://www.thingiverse.com/thing:7460084), [reflector mount](https://www.thingiverse.com/thing:7460086)

Docs: [parts](docs/bom.md), wiring for the [IR beam](docs/wiring.svg) and [ultrasonic](docs/wiring-ultrasonic.svg), [pinout and sensors](docs/sensors.md), [user manual](docs/manual.md), [BLE protocol](docs/ble-protocol.md).

## How it works

- **Ready:** front green, rear red.
- **Run in progress:** front red, rear green.
- **Looking for the rider's plate (app, group mode):** a red column runs left and right.
- **No reflection (IR beam):** both yellow.
- **Sensor not responding:** both red.
- **No phone connected:** both blink blue, timing is off.

Time is taken on the device, so BLE latency does not matter. Triggers are ignored for 3 s after the start and 2 s after the finish.

## Flashing from the browser

1. Open **https://install.jimkhana.com/** in Chrome or Edge on a computer.
2. Choose the sensor.
3. Connect the board over USB-C (data cable), press "Connect and flash", choose the port.
4. At 100%, press RESET.

No port in the list? Hold BOOT, connect USB, release BOOT.

Or take a `.bin` from the [releases](https://github.com/Jimkhana/jimkhana-timer/releases) and write it at `0x0`: `esptool.py write_flash 0x0 <file>`.

## Building

You need [PlatformIO](https://platformio.org/).

```bash
cd firmware
pio run -e c3-beam -t upload    # or c3-beam-nc, c3-hcsr04
pio device monitor
```

Settings are in `firmware/include/config.h`.

## Status

Early stage. Tested indoor only.

## License

[MIT](LICENSE). Jimkhana is the name of this project; it is not affiliated with the owners of the GYMKHANA trademarks.
