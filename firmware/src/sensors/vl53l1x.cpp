// ST VL53L1X time-of-flight IR rangefinder, I2C (Pololu library).
// Up to ~4 m indoors; outdoors in sunlight expect noticeably less.
#include <VL53L1X.h>
#include <Wire.h>

#include "sensor.h"

#include "config.h"
#include "pins.h"

namespace {

class Vl53l1xSensor : public GateSensor {
 public:
  const char *name() const override { return "VL53L1X (ToF)"; }

  bool begin() override {
    Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
    Wire.setClock(400000);
    tof_.setBus(&Wire);
    tof_.setTimeout(100);
    if (!tof_.init()) return false;
    tof_.setDistanceMode(VL53L1X::Long);
    tof_.setMeasurementTimingBudget(VL53L1X_BUDGET_US);
    tof_.startContinuous(VL53L1X_BUDGET_US / 1000);
    return true;
  }

  bool poll(uint32_t &tsUs) override {
    if (!tof_.dataReady()) return false;
    uint32_t now = micros();
    uint16_t mm = tof_.read(false);
    bool valid = tof_.ranging_data.range_status == VL53L1X::RangeValid;
    if (gate_.update(valid ? mm / 10 : -1)) {
      tsUs = now;
      return true;
    }
    return false;
  }

 private:
  VL53L1X tof_;
  DistanceGate gate_{TRIGGER_CM};
};

}  // namespace

GateSensor *createVl53l1x() { return new Vl53l1xSensor(); }
