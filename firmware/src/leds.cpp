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

// Side of the square matrix: 16 pixels -> 4, 9 -> 3.
static constexpr int side(int n, int s = 1) {
  return (s + 1) * (s + 1) > n ? s : side(n, s + 1);
}
static constexpr int SIDE = side(LED_MATRIX_PIXELS);
static_assert(SIDE * SIDE == LED_MATRIX_PIXELS, "LED_MATRIX_PIXELS must be a square");

static int pixelAt(int column, int row) {
  int line = LED_MATRIX_ROTATED ? column : row;
  int pos = LED_MATRIX_ROTATED ? row : column;
  if (LED_MATRIX_SERPENTINE && line % 2) pos = SIDE - 1 - pos;
  return line * SIDE + pos;
}

static void paintColumn(Adafruit_NeoPixel &m, int column, uint32_t color) {
  m.clear();
  for (int row = 0; row < SIDE; row++) m.setPixelColor(pixelAt(column, row), color);
  m.show();
}

int ledsWaitSteps() { return SIDE > 1 ? 2 * (SIDE - 1) : 1; }

void ledsBegin() {
  for (Adafruit_NeoPixel *m : {&front, &rear}) {
    m->begin();
    m->setBrightness(BRIGHTNESS);
    m->clear();
    m->show();
  }
}

void ledsShow(LedMode mode, int step) {
  const uint32_t red = Adafruit_NeoPixel::Color(255, 0, 0);
  const uint32_t green = Adafruit_NeoPixel::Color(0, 255, 0);
  const uint32_t blue = Adafruit_NeoPixel::Color(0, 0, 255);
  const uint32_t yellow = Adafruit_NeoPixel::Color(170, 100, 0);

  switch (mode) {
    case LedMode::Waiting:
      paint(front, green);
      paint(rear, red);
      break;
    case LedMode::Wait: {
      // 0 1 2 3 2 1, 0 1 2 3 2 1...
      int column = step < SIDE ? step : ledsWaitSteps() - step;
      paintColumn(front, column, red);
      paintColumn(rear, column, red);
      break;
    }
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
