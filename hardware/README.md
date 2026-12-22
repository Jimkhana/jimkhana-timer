# Enclosures and mounts

Models for 3D printing: the timer enclosure and the reflector mount. Both go on a tripod, so the sensor and the reflector are easy to set at the same height (40–60 cm above the ground, see the [manual](../docs/manual.md#placement-and-aiming-at-the-reflector)).

| Folder | What | Version |
|---|---|---|
| [`enclosure-slim/slimForTripod_V1.1/`](enclosure-slim/slimForTripod_V1.1/) | slim timer enclosure for a tripod | 1.1 |
| [`enclosure-slim/EnclosureLightsWindow.stl`](enclosure-slim/EnclosureLightsWindow.stl) | matrix window, print 2 pcs in clear plastic | |
| [`Reflector/`](Reflector/) | tripod mount for the reflector | 1 |

## Timer enclosure: `enclosure-slim/slimForTripod_V1.1/`

| File | What | Dimensions, mm |
|---|---|---|
| `EnclosureSlimForTripod.stl` | body: matrices on the large faces, M18 sensor on the end face, USB-C, button, tripod mount | 26 × 68 × 57 |
| `EnclosereCover.stl` | enclosure cover | 26 × 68 × 8 |
| `ESP32_cover.stl` | cover for the ESP32-C3 SuperMini board inside the enclosure | 22.5 × 26.6 × 3.4 |
| `../EnclosureLightsWindow.stl` | window in front of a matrix, 2 pcs (front and rear) | 33.5 × 33.5 × 2 |

The windows are printed in clear plastic (clear PETG or PLA) and glued into the enclosure in front of the matrices.

Inside: an ESP32-C3 SuperMini, two WS2812B 4×4 matrices, a 12 mm button, an M18 sensor (IR beam, for example E3F-R2N1 or Chux G18-3B2NC) and, for the IR beam, an MT3608 boost converter. Wiring diagram: [docs/wiring.svg](../docs/wiring.svg), parts: [docs/bom.md](../docs/bom.md).

## Reflector mount: `Reflector/`

| File | What | Dimensions, mm |
|---|---|---|
| `ReflectorMountForTripod_V1.stl` | plate for the reflector with a tripod mount | 50 × 83 × 11 |

The reflector goes with its flat side towards the sensor, perpendicular to the beam.

## Printing

PLA or PETG; for outdoor use and sunlight, PETG or ASA is better. If you print an enclosure for the TF-Luna lidar, it needs a window for the sensor: the TF-Luna has no protection of its own.

## Older versions

The OpenSCAD enclosure with a perfboard layout (`hardware/enclosure/`) and the split slim enclosure cut by a script (`hardware/enclosure-slim/*.stl`, `split_case.py`) have been removed. You can get them from the git history; the last commit that has them is `bda36fb`.

## License

| What | License |
|---|---|
| Timer enclosure: `enclosure-slim/` (body, cover, ESP32 cover, windows) | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/), text in [LICENSE](LICENSE), because the ESP32 mount is based on someone else's model (see Credits) |
| Reflector mount: `Reflector/` | MIT, like the rest of the repository ([LICENSE](../LICENSE)); the model is entirely our own |

## Credits

The ESP32 board mount in the enclosure, including `ESP32_cover.stl`, is based on [ESP32 C3 SuperMini Case](https://www.thingiverse.com/thing:6881348) by [alberplayer](https://www.thingiverse.com/alberplayer/designs), licensed under [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/). Changes: integrated into the Jimkhana enclosure.

That model is itself a remix of [ESP32 DevKit Case](https://www.thingiverse.com/thing:4125952) by [bkgoodman](https://www.thingiverse.com/bkgoodman/designs), licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).
