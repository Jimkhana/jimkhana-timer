#pragma once
// Pin maps, one per supported board. The board is set by the PlatformIO
// environment (-DJK_BOARD=...), see platformio.ini. Wiring: docs/sensors.md.

#include "config.h"

#if JK_BOARD == BOARD_C3_SUPERMINI
// ESP32-C3 SuperMini (main target). Every sensor has its own pins, so the
// beam input, UART and I2C can all be wired at once. Still free: GPIO3.
// Avoid GPIO2/8/9 (strapping; 8 = onboard LED, 9 = BOOT) and 18/19 (USB).
constexpr int PIN_LED_FRONT = 0;  // WS2812B DIN, front matrix (direct; add 74AHCT125 if colours glitch)
constexpr int PIN_LED_REAR  = 1;  // WS2812B DIN, rear matrix (direct; add 74AHCT125 if colours glitch)
constexpr int PIN_BUTTON    = 4;  // BLE reset button to GND

constexpr int PIN_BEAM_OUT = 5;   // NPN output, internal pull-up
constexpr int PIN_LIDAR_RX = 20;  // board RX <- lidar TX
constexpr int PIN_LIDAR_TX = 21;  // board TX -> lidar RX
constexpr int PIN_I2C_SDA  = 6;
constexpr int PIN_I2C_SCL  = 7;
constexpr int PIN_US_TRIG  = 10;
constexpr int PIN_US_ECHO  = 5;   // 5 V on HC-SR04: 1k/2k divider!

#elif JK_BOARD == BOARD_TDISPLAY_S3
// LilyGO T-Display S3 (optional; its display is not used). Free GPIOs:
// 1, 2, 3, 10-13, 16-18, 21, 43, 44.
constexpr int PIN_LED_FRONT = 10;  // WS2812B DIN, front matrix
constexpr int PIN_LED_REAR  = 11;  // WS2812B DIN, rear matrix
constexpr int PIN_BUTTON    = 14;  // onboard right button (or external to GND)

constexpr int PIN_BEAM_OUT = 16;
constexpr int PIN_LIDAR_RX = 18;
constexpr int PIN_LIDAR_TX = 17;
constexpr int PIN_I2C_SDA  = 43;  // STEMMA QT / Qwiic connector
constexpr int PIN_I2C_SCL  = 44;
constexpr int PIN_US_TRIG  = 17;
constexpr int PIN_US_ECHO  = 18;  // 5 V on HC-SR04: 1k/2k divider!

#else
#error "Unknown JK_BOARD, see include/config.h"
#endif
