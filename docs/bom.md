# Jimkhana: bill of materials (BOM), minimal version

Prices are in Polish zloty as of 2026-12-01, with delivery to Poland (pl.aliexpress.com, VAT included). These are "from" prices in the search results: for listings with several variants the real price depends on the variant you choose. Delivery is usually free from 40 zł per seller; small items from different sellers may add delivery costs. The product pages were behind a captcha, so sellers were checked only by listing title.

Not counted: the enclosure and the reflector mount (3D printed, models in [hardware](../hardware/)), wires and prototyping boards (assumed to be at hand), a power bank and a USB-C cable (your own).

## Parts

| # | Part | Qty | Listing | Price, zł | Note |
|---|---|---|---|---|---|
| 1 | ESP32-C3 SuperMini (Wi-Fi, BLE 5, USB-C) | 1 | [1005007446721319](https://pl.aliexpress.com/item/1005007446721319.html) | 8.33 | Bestseller, 4.9★, 5000+ sold |
| 2 | E3F retroreflective sensor, 6–36 V, NPN NO, 2 m | 1 | [1005005921403973](https://pl.aliexpress.com/item/1005005921403973.html) | 19.39 | 4.9★, 1000+ sold. Choose the **2M, NPN, NO** variant (E3F-R2N1) |
| 2a | MT3608 boost converter (5 → 12 V for the sensor) | 1 | [1005012720718207](https://pl.aliexpress.com/item/1005012720718207.html) | 7.99 | Bestseller, 4.9★. Set 12 V with the trimmer before connecting the sensor |
| 3 | TD-08 reflector | 1 (pack of 10) | [1005008926248053](https://pl.aliexpress.com/item/1005008926248053.html) | 12.11 | Skip it if the sensor comes with a reflector |
| 4 | WS2812B 4×4 matrix (16 LEDs) | 2 | [1005010214317679](https://pl.aliexpress.com/item/1005010214317679.html) | 2 × 5.89 | 4.9★, 5000+ sold. Front and rear |
| 5 | 74AHCT125 level shifter, DIP-14 | 1 (pack of 5) | [1005007655828920](https://pl.aliexpress.com/item/1005007655828920.html) | 11.19 | One chip for both matrices. 4.9★, 3000+ sold |
| 6 | 12 mm button, metal, waterproof, momentary | 1 | [1005002509687799](https://pl.aliexpress.com/item/1005002509687799.html) | 5.19 | 4.9★, 10,000+ sold. BLE reset. There is a variant with a 5 V backlight (could show BLE status) |

**Total: ≈ 76 zł (about €18).** Without the level shifter ≈ 65 zł, if the matrices work directly from 3.3 V.

3×3 matrices as a ready-made board are hard to find on AliExpress. There is a listing of round WS2812 boards with a 9-LED variant ([1005001699505465](https://pl.aliexpress.com/item/1005001699505465.html), from 1.64 zł for the 1-bit variant; the 9-bit price is not shown in the search results). The 4×4 square at 5.89 zł is cheap, brighter and easier to mount, so that is the one counted here. In the firmware it simply means 16 pixels instead of 9.

## Sensor power

The 6–36 V E3F-R2N1 sensor runs from 12 V: the MT3608 boosts 5 V USB to 12 V. There are 5–36 V versions of the E3F that need no boost converter ([1005004694180386](https://pl.aliexpress.com/item/1005004694180386.html), 14.51 zł), but at 5 V they work at their lower limit, and that listing is rated 3.9★. That is why the more reliable option with a boost converter was chosen.

## Is USB current enough

| Consumer | Current |
|---|---|
| Two 4×4 matrices, one colour lit (red or green), full brightness | 2 × 16 × 20 mA = 640 mA |
| Same at 50% brightness (usually enough outdoors) | ~320 mA |
| ESP32-C3 with BLE | up to ~100 mA |
| E3F sensor through the MT3608 (at the 5 V input) | ~50–70 mA |
| **Total** | **~0.45 A (up to ~0.8 A at full brightness)** |

An ordinary power bank delivers 1–2 A, so that is enough. Do not use white on the whole matrix (60 mA per LED), and limit the brightness in the firmware. Power the matrices from the board's 5V pin with thicker wires, and put a 470–1000 µF capacitor at the input of each matrix.

## 3.3 V logic

At 5 V supply, the WS2812B reads a signal as high from 0.7 × 5 = 3.5 V, while the ESP32 outputs 3.3 V. It often works anyway, but it is borderline: colour glitches are possible, especially on the long wire to the rear matrix. The current design has no level shifter (DIN is connected directly, see [wiring.svg](wiring.svg)); if the colours glitch, add a 74AHCT125. It runs from 5 V, accepts 3.3 V at the input and outputs 5 V. It has 4 channels, so one chip is enough for both matrices. Put a 330 Ω resistor in series with each data line, next to the matrix.

## ESP32-C3 SuperMini pinout

Wiring diagram for all the parts: [wiring.svg](wiring.svg).

![Wiring diagram](wiring.svg)


| Purpose | GPIO | Note |
|---|---|---|
| Front matrix (DIN directly) | 0 | If the colours glitch, put the 74AHCT125 back |
| Rear matrix (DIN directly) | 1 | If the colours glitch, put the 74AHCT125 back |
| BLE reset button | 4 | INPUT_PULLUP, button to GND |
| E3F sensor (digital input, interrupt) | 5 | INPUT_PULLUP or 10 kΩ to 3.3 V. The output is an open collector, so 12 V never reaches the GPIO |
| I2C SDA (for the future) | 6 | |
| I2C SCL | 7 | |
| UART RX (lidar, for the future) | 20 | |
| UART TX | 21 | |
| Free | 3 (10 is taken by HC-SR04 TRIG; plus 2, 8, 9) | 2, 8, 9 are strapping pins (8 is the on-board LED, 9 is BOOT) |

Sensor: brown → +12 V (MT3608 output), blue → GND, black → GPIO5. The MT3608 input comes from the board's 5V pin.

## Sensor comparison (from the previous version)

| Sensor | Price | Distance | Sunlight | Drawbacks |
|---|---|---|---|---|
| **E3F-R2N1 + reflector (chosen)** | ~32 zł | up to 2 m | Modulated IR, sunlight hardly matters | Reflector needed opposite |
| E3Z-B61 ([1005005490261253](https://pl.aliexpress.com/item/1005005490261253.html)) | ~70 zł | up to 4 m | Same | More expensive; get it if the gate is wider than 2 m |
| KY-008 laser + receiver | ~6 zł | metres | Gets washed out | Power on both sides, alignment |
| JSN-SR04T ultrasonic | ~16 zł | up to 4.5 m | Not affected | Error up to ±50 ms |
| E18-D80NK IR | ~10 zł | up to 80 cm | Interferes | Range too short |
| TF-Luna lidar | 65–125 zł | up to 8 m | Tolerable | Expensive, no housing or protection of its own |

## Board comparison (from the previous version)

| Board | Price | Bluetooth | Drawbacks |
|---|---|---|---|
| **ESP32-C3 SuperMini (chosen)** | ~8 zł | BLE 5.0 | Some batches have a weak antenna |
| ESP32 DevKit V1 | ~11 zł | BLE 4.2 | Large |
| ESP32-S3 SuperMini/Zero | 25–50 zł | BLE 5.0 | More expensive with no benefit |

The firmware supports the ESP32-C3, WS2812B matrices, the button and the digital sensor. UART and I2C sensors remain available as an option.

## Allegro option (prices as of 2026-12-02)

Two sellers, both with free delivery through Allegro Smart (from 49.90 zł per seller).

| # | Part | Seller | Listing | Price, zł |
|---|---|---|---|---|
| 1 | ESP32-C3 Super Mini, pin headers soldered | elektroweb | [19093214862](https://allegro.pl/oferta/19093214862) | 24.90 |
| 2 | MT3608 step-up | elektroweb | [17224009179](https://allegro.pl/oferta/17224009179) | 3.90 |
| 3 | WS2812B 4×4 matrix | elektroweb | [18910729183](https://allegro.pl/oferta/18910729183) | 2 × 6.90 |
| 4 | BS-33B M12 button (≈12 mm), waterproof, momentary | elektroweb | [11973662360](https://allegro.pl/oferta/11973662360) | 4.99 |
| 5 | 3.3/5 V level converter, 4 channels (BSS138) | elektroweb | [19093219852](https://allegro.pl/oferta/19093219852) | 2.90 |
| 6 | Chux G18-3B2NC retroreflective sensor, M18, 2 m, NPN NO/NC, 10–30 V, **reflector included** | jmtcontrol | [15609275016](https://allegro.pl/oferta/15609275016) | 70.00 |

**Total: 120.49 zł, delivery 0 zł with Smart** (without Smart, about 20 zł more for two parcels). Next-day delivery.

Differences from the AliExpress option:
- The sensor is more expensive (70 zł versus ≈ 32 zł with a reflector): there are no cheap E3F sensors on Allegro. The Chux G18 is the same type, takes 10–30 V and works from the MT3608 at 12 V.
- Instead of the 74AHCT125, a bidirectional BSS138 converter from the same seller is used: the 74AHCT125 is only available from another seller, while the 2.90 zł converter brought the elektroweb order up to free delivery. For a WS2812 on a short wire it is usually good enough; if the colours glitch, add an SN74AHCT125N ([18201655330](https://allegro.pl/oferta/18201655330), 6.60 zł).

Comparison: AliExpress ≈ 76 zł, delivery in 2–3 weeks. Allegro 120.49 zł, next-day delivery.
