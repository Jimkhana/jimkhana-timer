# Parts

You also need a power bank (1 A or more), a USB-C cable, wires and 3D printed parts: [timer](https://www.thingiverse.com/thing:7460084) and, for the IR beam, [reflector mount](https://www.thingiverse.com/thing:7460086). Wiring and pinout: [sensors.md](sensors.md).

| Part | Qty | Note |
|---|---|---|
| ESP32-C3 SuperMini | 1 | |
| WS2812B 4×4 matrix | 2 | |
| 8 mm button, momentary | 1 | With a 5 V backlight |
| IR sensor: E3F-R2N1 or Chux G18-3B2NC | 1 | E3F: 2 m, NPN, NO, flash `c3-beam`. Chux: NC, flash `c3-beam-nc` |
| Reflector TD-08 | 1 | Skip if the sensor comes with one |
| MT3608 boost converter | 1 | Set 12 V before connecting the sensor |

Gate wider than 2 m: E3Z-B61, up to 4 m, instead of the E3F.

Ultrasonic version: HC-SR04 or JSN-SR04T plus 1 kΩ and 2 kΩ resistors instead of the IR sensor, reflector and MT3608.

## Notes

- The whole timer draws ~0.45 A, up to ~0.8 A at full brightness. Do not use white on the matrices.
- Put a 470–1000 µF capacitor at the input of each matrix.
- Keep the DIN wires short: 3.3 V logic is borderline for the WS2812B. If the colours glitch, shorten the wire or lower the brightness.
