#include "leds.h"

#include <Adafruit_NeoPixel.h>

#include "config.h"
#include "pins.h"

// Red, green and blue light one channel per pixel, ~20 mA at full
// brightness; yellow mixes two channels at reduced levels to draw about the
// same. Scale brightness so both matrices
// together stay within LED_CURRENT_BUDGET_MA.
static constexpr int MA_PER_PIXEL = 20;
static constexpr int FULL_MA = 2 * LED_MATRIX_PIXELS * MA_PER_PIXEL;
static constexpr uint8_t BRIGHTNESS =
    LED_CURRENT_BUDGET_MA >= FULL_MA ? 255 : LED_CURRENT_BUDGET_MA * 255 / FULL_MA;

static Adafruit_NeoPixel front(LED_MATRIX_PIXELS, PIN_LED_FRONT, NEO_GRB + NEO_KHZ800);
static Adafruit_NeoPixel rear(LED_MATRIX_PIXELS, PIN_LED_REAR, NEO_GRB + NEO_KHZ800);

static void paint(Adafruit_NeoPixel &m, uint32_t color) {
  m.fill(color);
  m.show();
}

void ledsBegin() {
  for (Adafruit_NeoPixel *m : {&front, &rear}) {
    m->begin();
    m->setBrightness(BRIGHTNESS);
    m->clear();
    m->show();
  }
}

void ledsShow(LedMode mode) {
  const uint32_t red = Adafruit_NeoPixel::Color(255, 0, 0);
  const uint32_t green = Adafruit_NeoPixel::Color(0, 255, 0);
  const uint32_t blue = Adafruit_NeoPixel::Color(0, 0, 255);
  const uint32_t yellow = Adafruit_NeoPixel::Color(170, 100, 0);

  switch (mode) {
    case LedMode::Waiting:
      paint(front, green);
      paint(rear, red);
      break;
    case LedMode::Running:
      paint(front, red);
      paint(rear, green);
      break;
    case LedMode::SensorError:
      paint(front, red);
      paint(rear, red);
      break;
    case LedMode::NoReflection:
      paint(front, yellow);
      paint(rear, yellow);
      break;
    case LedMode::Blue:
      paint(front, blue);
      paint(rear, blue);
      break;
    case LedMode::Off:
      paint(front, 0);
      paint(rear, 0);
      break;
  }
}
