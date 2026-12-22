#pragma once
// Jimkhana build configuration.
//
// Build from what you have: pick the board and the gate sensor, flash, done.
// Each PlatformIO environment is one board + sensor combination, named
// <board>-<sensor>:
//
//   pio run -e c3-beam -t upload        // ESP32-C3 SuperMini + IR beam
//   pio run -e c3-tfmini -t upload      // ESP32-C3 SuperMini + TFmini Plus lidar
//   pio run -e tdisplay-vl53l1x ...     // T-Display S3 + VL53L1X ToF
//
// boards:  c3 (ESP32-C3 SuperMini, main target), tdisplay (LilyGO T-Display S3)
// sensors: beam, tfmini, tfluna, vl53l1x, hcsr04
//
// You can also force the sensor here (JK_SENSOR) and keep any environment.
// Wiring: docs/sensors.md. Pins: include/pins.h.

// Boards (set by the environment, because the board also picks the chip).
#define BOARD_C3_SUPERMINI 1
#define BOARD_TDISPLAY_S3  2

#ifndef JK_BOARD
#error "JK_BOARD is not set: build one of the environments in platformio.ini"
#endif

// Sensors.
#define SENSOR_BEAM    1  // IR beam to a reflector, NPN open collector
#define SENSOR_TFMINI  2  // distance, UART
#define SENSOR_VL53L1X 3  // distance, I2C
#define SENSOR_HCSR04  4  // distance, trigger/echo
#define SENSOR_TFLUNA  5  // distance, UART (same protocol as TFmini Plus)

// Uncomment to override the environment:
// #undef JK_SENSOR
// #define JK_SENSOR SENSOR_TFMINI
#ifndef JK_SENSOR
#define JK_SENSOR SENSOR_BEAM
#endif

// ---------------------------------------------------------------------------
// Indication: two WS2812B matrices (front, rear), each on its own pin.

// Pixels per matrix (4x4 = 16, 3x3 = 9).
#ifndef LED_MATRIX_PIXELS
#define LED_MATRIX_PIXELS 16
#endif

// Current the LEDs may draw in total, mA. With ~130 mA for the board and the
// sensor this keeps the whole timer within ~0.5 A from USB. Brightness is
// derived from it: only one colour channel per pixel is ever lit, ~20 mA at
// full brightness, so 2 x 16 px at 370 mA gives brightness ~147 of 255.
#ifndef LED_CURRENT_BUDGET_MA
#define LED_CURRENT_BUDGET_MA 370
#endif

// Pixel order inside a matrix, used to draw a vertical column (WAIT). Default:
// rows go left to right, DIN at a corner. SERPENTINE: every other row runs
// backwards. ROTATED: the matrix is mounted a quarter turn, so what the wiring
// calls a row stands upright (set it if the WAIT bar comes out horizontal).
#ifndef LED_MATRIX_SERPENTINE
#define LED_MATRIX_SERPENTINE 0
#endif
#ifndef LED_MATRIX_ROTATED
#define LED_MATRIX_ROTATED 0
#endif

// How long the WAIT bar stays on one column, ms.
#ifndef WAIT_STEP_MS
#define WAIT_STEP_MS 120
#endif

// Beam blocked longer than this shows yellow on both matrices ("no
// reflection": reflector not aimed or something stands in the gate), ms.
// IR beam only; distance sensors cannot tell.
#ifndef NO_REFLECTION_MS
#define NO_REFLECTION_MS 2000
#endif

// ---------------------------------------------------------------------------
// Button (to GND, internal pull-up)
//   short press: abort the run, back to READY (same as the RESET command)
//   hold BUTTON_LONG_MS: BLE reset, drops the connected phone and bonds

#ifndef BUTTON_LONG_MS
#define BUTTON_LONG_MS 3000
#endif

// ---------------------------------------------------------------------------
// Timing logic (all sensors)

// Ignore re-triggers right after START (rest of the motorcycle passing), ms.
#ifndef ARM_DELAY_MS
#define ARM_DELAY_MS 3000
#endif

// Ignore triggers right after FINISH, so the rest of the motorcycle leaving
// the gate does not start a new run, ms.
#ifndef COOLDOWN_MS
#define COOLDOWN_MS 2000
#endif

// ---------------------------------------------------------------------------
// IR beam (retroreflective, NPN open collector)

#define BEAM_NO 0  // normally open: output pulls LOW while the beam is blocked
#define BEAM_NC 1  // normally closed: output pulls LOW while the beam is clear

// E3F-R2N1 (the BOM sensor) is NO: the default. Chux G18-3B2NC is NC: build
// a *-beam-nc environment. The type cannot be detected at runtime: with no
// reflector in front of it an NO sensor looks exactly like a clear NC one.
#ifndef BEAM_OUTPUT
#define BEAM_OUTPUT BEAM_NO
#endif

// Edges closer than this to the previous accepted one are ignored, us.
#ifndef BEAM_DEBOUNCE_US
#define BEAM_DEBOUNCE_US 5000
#endif

// ---------------------------------------------------------------------------
// Distance sensors: the gate counts as blocked when something is closer than
// TRIGGER_CM. Set it a bit shorter than the distance to the far side of the
// gate (cone, post, wall), or the far side itself will trigger. Defaults sit
// inside each sensor's reliable outdoor range.
#ifndef TRIGGER_CM
#if JK_SENSOR == SENSOR_TFMINI || JK_SENSOR == SENSOR_TFLUNA
#define TRIGGER_CM 300
#elif JK_SENSOR == SENSOR_VL53L1X
#define TRIGGER_CM 200
#else
#define TRIGGER_CM 200
#endif
#endif

// VL53L1X timing budget, us. 33000 is the minimum for long distance mode
// (~30 readings/s). Larger budget: longer range, slower response.
#ifndef VL53L1X_BUDGET_US
#define VL53L1X_BUDGET_US 33000
#endif

// HC-SR04: one ping every HCSR04_PERIOD_US, echo longer than
// HCSR04_TIMEOUT_US (~4.3 m) counts as "nothing there".
#ifndef HCSR04_PERIOD_US
#define HCSR04_PERIOD_US 40000
#endif
#ifndef HCSR04_TIMEOUT_US
#define HCSR04_TIMEOUT_US 25000
#endif

// ---------------------------------------------------------------------------
// Sensor model reported to the app over BLE (Info characteristic,
// "SENSOR <model>"). The app stores each run as "Jimkhana-<model>", so keep
// these stable: no spaces, change only together with docs/ble-protocol.md.
#if JK_SENSOR == SENSOR_BEAM && BEAM_OUTPUT == BEAM_NC
#define JK_SENSOR_MODEL "IRBeam-NC"
#elif JK_SENSOR == SENSOR_BEAM
#define JK_SENSOR_MODEL "IRBeam-NO"
#elif JK_SENSOR == SENSOR_TFMINI
#define JK_SENSOR_MODEL "TFminiPlus"
#elif JK_SENSOR == SENSOR_TFLUNA
#define JK_SENSOR_MODEL "TFLuna"
#elif JK_SENSOR == SENSOR_VL53L1X
#define JK_SENSOR_MODEL "VL53L1X"
#elif JK_SENSOR == SENSOR_HCSR04
#define JK_SENSOR_MODEL "HCSR04"
#else
#error "JK_SENSOR_MODEL is not defined for this sensor"
#endif
