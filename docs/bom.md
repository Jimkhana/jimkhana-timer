# Parts

You also need a power bank (1 A or more), a USB-C cable, wires and 3D printed parts: [timer](https://www.thingiverse.com/thing:7460084) and, for the IR beam, [reflector mount](https://www.thingiverse.com/thing:7460086). Wiring and pinout: [sensors.md](sensors.md).

## AliExpress

Listings as of 2026-12-01.

| Part | Qty | Listing | Note |
|---|---|---|---|
| ESP32-C3 SuperMini | 1 | [1005007446721319](https://pl.aliexpress.com/item/1005007446721319.html) | |
| WS2812B 4×4 matrix | 2 | [1005010214317679](https://pl.aliexpress.com/item/1005010214317679.html) | |
| 12 mm button, momentary | 1 | [1005002509687799](https://pl.aliexpress.com/item/1005002509687799.html) | Take the 5 V backlight |
| E3F-R2N1 IR sensor | 1 | [1005005921403973](https://pl.aliexpress.com/item/1005005921403973.html) | Choose **2M, NPN, NO** |
| Reflector TD-08 | 1 | [1005008926248053](https://pl.aliexpress.com/item/1005008926248053.html) | Skip if the sensor comes with one |
| MT3608 boost converter | 1 | [1005012720718207](https://pl.aliexpress.com/item/1005012720718207.html) | Set 12 V before connecting the sensor |

Gate wider than 2 m: [E3Z-B61](https://pl.aliexpress.com/item/1005005490261253.html), up to 4 m, instead of the E3F.

Ultrasonic version: HC-SR04 or JSN-SR04T plus 1 kΩ and 2 kΩ resistors instead of the E3F, reflector and MT3608.

## Allegro (Poland)

Listings as of 2026-12-02.

| Part | Qty | Listing | Note |
|---|---|---|---|
| ESP32-C3 SuperMini | 1 | [19093214862](https://allegro.pl/oferta/19093214862) | |
| WS2812B 4×4 matrix | 2 | [18910729183](https://allegro.pl/oferta/18910729183) | |
| BS-33B M12 button | 1 | [11973662360](https://allegro.pl/oferta/11973662360) | |
| Chux G18-3B2NC IR sensor | 1 | [15609275016](https://allegro.pl/oferta/15609275016) | Reflector included. NC: flash `c3-beam-nc` |
| MT3608 boost converter | 1 | [17224009179](https://allegro.pl/oferta/17224009179) | Set 12 V before connecting the sensor |

## Notes

- The whole timer draws ~0.45 A, up to ~0.8 A at full brightness. Do not use white on the matrices.
- Put a 470–1000 µF capacitor at the input of each matrix.
- Keep the DIN wires short: 3.3 V logic is borderline for the WS2812B. If the colours glitch, shorten the wire or lower the brightness.
