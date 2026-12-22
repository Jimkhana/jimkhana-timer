#pragma once
// Two WS2812B matrices, front and rear, each on its own data pin.

enum class LedMode {
  Waiting,      // front green, rear red: you may start
  Running,      // front red, rear green
  SensorError,  // both red: sensor does not respond
  NoReflection, // both yellow: beam blocked for long, reflector not aimed
  Blue,         // both blue: one flash of the "no phone" / BLE reset blinks
  Off,          // both dark: pause between blue flashes
};

void ledsBegin();
void ledsShow(LedMode mode);
