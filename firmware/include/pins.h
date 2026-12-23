#pragma once
// ESP32-C3 SuperMini pins. Free: GPIO3, 6, 7, 20, 21.
// Avoid GPIO2/8/9 (strapping; 8 = onboard LED, 9 = BOOT) and 18/19 (USB).

constexpr int PIN_LED_FRONT = 0;  // WS2812B DIN, front matrix (direct)
constexpr int PIN_LED_REAR  = 1;  // WS2812B DIN, rear matrix (direct)
constexpr int PIN_BUTTON    = 4;  // to GND, internal pull-up

constexpr int PIN_BEAM_OUT = 5;   // NPN output, internal pull-up
constexpr int PIN_US_TRIG  = 10;
constexpr int PIN_US_ECHO  = 5;   // 5 V on HC-SR04: 1k/2k divider!
