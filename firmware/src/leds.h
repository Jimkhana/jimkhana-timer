#pragma once
// Two WS2812B matrices, front and rear, each on its own data pin.

enum class LedMode {
  Waiting,      // front green, rear red: you may start
  Wait,         // both: red column running left and right (WAIT command)
  Running,      // front red, rear green
  SensorError,  // both red: sensor does not respond
  NoReflection, // both yellow: beam blocked for long, reflector not aimed
  Blue,         // both blue: one flash of the "no phone" / BLE reset blinks
  Off,          // both dark: pause between blue flashes
};

void ledsBegin();
// Number of steps in one there-and-back pass of the Wait column.
int ledsWaitSteps();
// [step] picks the column in LedMode::Wait, other modes ignore it.
void ledsShow(LedMode mode, int step = 0);
