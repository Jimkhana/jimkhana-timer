// Benewake TFmini Plus and TF-Luna lidars: same UART protocol, 115200 baud,
// 9-byte frames at 100 Hz. TF-Luna: leave pin 5 (config) floating or at
// 3.3 V to stay in UART mode.
#include "sensor.h"

#include "config.h"
#include "pins.h"

namespace {

class TfminiSensor : public GateSensor {
 public:
  explicit TfminiSensor(const char *name) : name_(name) {}
  const char *name() const override { return name_; }

  bool begin() override {
    uart_.begin(115200, SERIAL_8N1, PIN_LIDAR_RX, PIN_LIDAR_TX);
    // The lidar streams frames on its own; wait for the first one.
    uint32_t t0 = millis();
    while (millis() - t0 < 500) {
      if (readCm() >= 0) return true;
      delay(5);
    }
    return false;
  }

  bool poll(uint32_t &tsUs) override {
    int cm;
    while ((cm = readCm()) >= 0) {
      if (gate_.update(cm)) {
        tsUs = micros();
        return true;
      }
    }
    return false;
  }

 private:
  // Reads one frame (header 0x59 0x59). Returns distance in cm (0 when the
  // lidar sees nothing in range), or -1 if no complete frame is available.
  int readCm() {
    while (uart_.available() >= 9) {
      if (uart_.read() != 0x59) continue;
      if (uart_.peek() != 0x59) continue;
      uart_.read();
      uint8_t buf[7];
      uart_.readBytes(buf, 7);
      uint8_t sum = 0x59 + 0x59;
      for (int i = 0; i < 6; i++) sum += buf[i];
      if (sum != buf[6]) continue;
      return buf[0] | (buf[1] << 8);
    }
    return -1;
  }

  const char *name_;
  HardwareSerial uart_{1};
  DistanceGate gate_{TRIGGER_CM};
};

}  // namespace

GateSensor *createTfmini() { return new TfminiSensor("TFmini Plus (lidar)"); }
GateSensor *createTfluna() { return new TfminiSensor("TF-Luna (lidar)"); }
