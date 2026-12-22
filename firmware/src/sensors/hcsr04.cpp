// HC-SR04 / JSN-SR04T ultrasonic rangefinder, non-blocking.
// A ping goes out every HCSR04_PERIOD_US; the echo pulse is timed by a GPIO
// interrupt, so loop() never waits on pulseIn(). Wide cone and ~25 pings/s:
// the least precise option, fine for training.
#include "sensor.h"

#include "config.h"
#include "pins.h"

namespace {

volatile uint32_t riseUs = 0;
volatile uint32_t fallUs = 0;
volatile bool echoDone = false;

void IRAM_ATTR onEcho() {
  uint32_t now = micros();
  if (digitalRead(PIN_US_ECHO)) {
    riseUs = now;
  } else {
    fallUs = now;
    echoDone = true;
  }
}

class HcSr04Sensor : public GateSensor {
 public:
  const char *name() const override { return "HC-SR04 (ultrasonic)"; }

  bool begin() override {
    pinMode(PIN_US_TRIG, OUTPUT);
    digitalWrite(PIN_US_TRIG, LOW);
    pinMode(PIN_US_ECHO, INPUT);
    attachInterrupt(digitalPinToInterrupt(PIN_US_ECHO), onEcho, CHANGE);
    // Probe: one ping must produce an echo pulse within the timeout,
    // otherwise the sensor is missing or ECHO is not wired.
    echoDone = false;
    ping();
    uint32_t t0 = micros();
    while (micros() - t0 < 60000) {
      if (echoDone) return true;
    }
    return false;
  }

  bool poll(uint32_t &tsUs) override {
    uint32_t now = micros();

    if (waiting_) {
      int cm;
      if (echoDone) {
        noInterrupts();
        uint32_t dur = fallUs - riseUs;
        interrupts();
        cm = dur < HCSR04_TIMEOUT_US ? int(dur / 58) : -1;
      } else if (now - pingUs_ > HCSR04_TIMEOUT_US + 2000) {
        cm = -1;  // no echo in time: nothing in range
      } else {
        return false;
      }
      waiting_ = false;
      if (gate_.update(cm)) {
        tsUs = pingUs_;
        return true;
      }
    }

    if (now - pingUs_ >= HCSR04_PERIOD_US) ping();
    return false;
  }

 private:
  void ping() {
    echoDone = false;
    digitalWrite(PIN_US_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(PIN_US_TRIG, LOW);
    pingUs_ = micros();
    waiting_ = true;
  }

  uint32_t pingUs_ = 0;
  bool waiting_ = false;
  DistanceGate gate_{TRIGGER_CM};
};

}  // namespace

GateSensor *createHcSr04() { return new HcSr04Sensor(); }
