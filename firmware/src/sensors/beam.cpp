// IR retroreflective beam sensor with NPN open-collector output
// (Chux G18-3B2NC, E3F-R2N1 and similar). The sensor shines modulated IR
// across the track onto a reflector; a motorcycle interrupts the beam and the
// output switches. The edge is caught by a GPIO interrupt, so the timestamp
// is accurate to microseconds (the sensor itself adds ~1 ms response time).
//
// NO or NC output is set by BEAM_OUTPUT (config.h, or the c3-beam-nc build).
#include "sensor.h"

#include "config.h"
#include "pins.h"

namespace {

// NPN output: "on" pulls the line LOW. NO sensors switch on when the beam is
// blocked, NC sensors switch off (the pull-up takes the line HIGH).
constexpr int blockedLevel = (BEAM_OUTPUT == BEAM_NO) ? LOW : HIGH;

// Line settle time after power-up before the level is trusted, ms.
constexpr uint32_t SETTLE_MS = 100;

volatile uint32_t lastEdgeUs = 0;
volatile uint32_t pendingUs = 0;
volatile bool pending = false;
volatile bool seenEdge = false;

// Fires on both edges; only the edge into the blocked level counts.
void IRAM_ATTR onChange() {
  uint32_t now = micros();
  if (digitalRead(PIN_BEAM_OUT) != blockedLevel) return;
  if (seenEdge && now - lastEdgeUs < BEAM_DEBOUNCE_US) return;
  seenEdge = true;
  lastEdgeUs = now;
  if (!pending) {
    pendingUs = now;
    pending = true;
  }
}

class BeamSensor : public GateSensor {
 public:
  const char *name() const override {
    return blockedLevel == LOW ? "IR beam, NPN NO" : "IR beam, NPN NC";
  }

  bool begin() override {
    pinMode(PIN_BEAM_OUT, INPUT_PULLUP);
    delay(SETTLE_MS);
    if (blocked()) {
      Serial.println("Beam: blocked at startup, check the reflector "
                     "(or the NO/NC build)");
    }
    attachInterrupt(digitalPinToInterrupt(PIN_BEAM_OUT), onChange, CHANGE);
    return true;
  }

  bool poll(uint32_t &tsUs) override {
    if (!pending) return false;
    noInterrupts();
    tsUs = pendingUs;
    pending = false;
    interrupts();
    return true;
  }

  bool blocked() override { return digitalRead(PIN_BEAM_OUT) == blockedLevel; }
};

}  // namespace

GateSensor *createBeam() { return new BeamSensor(); }
