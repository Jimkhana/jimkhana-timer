#pragma once
// Jimkhana build configuration. The sensor is set by the PlatformIO
// environment (see platformio.ini). Wiring: docs/sensors.md.

#define SENSOR_BEAM   1  // IR beam to a reflector, NPN open collector
#define SENSOR_HCSR04 2  // ultrasonic, trigger/echo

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
// IR beam only; the ultrasonic sensor cannot tell.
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
// the c3-beam-nc environment. The type cannot be detected at runtime: with no
// reflector in front of it an NO sensor looks exactly like a clear NC one.
#ifndef BEAM_OUTPUT
#define BEAM_OUTPUT BEAM_NO
#endif

// Edges closer than this to the previous accepted one are ignored, us.
#ifndef BEAM_DEBOUNCE_US
#define BEAM_DEBOUNCE_US 5000
#endif

// ---------------------------------------------------------------------------
// Ultrasonic: the gate counts as blocked when something is closer than
// TRIGGER_CM. Set it a bit shorter than the distance to the far side of the
// gate (cone, post, wall), or the far side itself will trigger.
#ifndef TRIGGER_CM
#define TRIGGER_CM 200
#endif

// HC-SR04P: one ping every HCSR04_PERIOD_US, echo longer than
// HCSR04_TIMEOUT_US (~4.3 m) counts as "nothing there".
#ifndef HCSR04_PERIOD_US
#define HCSR04_PERIOD_US 40000
#endif
#ifndef HCSR04_TIMEOUT_US
#define HCSR04_TIMEOUT_US 25000
#endif

// ---------------------------------------------------------------------------
// Versions reported to the app over BLE (Info characteristic).

// "PROTOCOL <n>". Raise it only when an app that knows the previous protocol
// would misbehave with this firmware. New events, commands and Info lines that
// an old app can ignore do not count. See docs/ble-protocol.md.
#define JK_PROTOCOL_VERSION 1

// "FIRMWARE <x.y.z>". Raise it for every release: tag v<x.y.z> must match (CI
// checks it).
#define JK_FIRMWARE_VERSION "0.1.0"

// ---------------------------------------------------------------------------
// Sensor model reported to the app over BLE (Info characteristic,
// "SENSOR <model>"). The app stores each run as "Jimkhana-<model>", so keep
// these stable: no spaces, change only together with docs/ble-protocol.md.
#if JK_SENSOR == SENSOR_BEAM && BEAM_OUTPUT == BEAM_NC
#define JK_SENSOR_MODEL "IRBeam-NC"
#elif JK_SENSOR == SENSOR_BEAM
#define JK_SENSOR_MODEL "IRBeam-NO"
#elif JK_SENSOR == SENSOR_HCSR04
#define JK_SENSOR_MODEL "HCSR04"
#else
#error "JK_SENSOR_MODEL is not defined for this sensor"
#endif
