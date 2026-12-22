#pragma once
#include <Arduino.h>

// A gate sensor reports one thing: the moment the gate became blocked.
// Every driver turns its raw signal (digital edge, distance reading) into
// that single event, so the timing logic in main.cpp does not care which
// sensor is fitted.
class GateSensor {
 public:
  virtual ~GateSensor() = default;

  // Human-readable sensor name for logs.
  virtual const char *name() const = 0;

  // Initialise hardware. Returns false if the sensor does not respond.
  virtual bool begin() = 0;

  // Call often from loop(). Returns true once per clear->blocked transition
  // and sets tsUs to the micros() timestamp of that transition.
  virtual bool poll(uint32_t &tsUs) = 0;

  // True while the gate is blocked right now. Used to show "no reflection"
  // when the beam stays blocked. Drivers that cannot tell return false.
  virtual bool blocked() { return false; }
};

// Turns a stream of distance readings into clear->blocked edges.
// cm <= 0 means "no valid reading" (nothing in range) and counts as clear.
class DistanceGate {
 public:
  explicit DistanceGate(int triggerCm) : triggerCm_(triggerCm) {}

  bool update(int cm) {
    bool blocked = cm > 0 && cm < triggerCm_;
    bool edge = blocked && !blocked_;
    blocked_ = blocked;
    return edge;
  }

 private:
  int triggerCm_;
  // Start as "blocked": a gate that is already blocked at power-up must
  // clear once before it can fire.
  bool blocked_ = true;
};

// Returns the sensor selected by JK_SENSOR in config.h.
GateSensor *createSensor();

// Driver factories (one per .cpp in src/sensors/).
GateSensor *createBeam();
GateSensor *createTfmini();
GateSensor *createTfluna();
GateSensor *createVl53l1x();
GateSensor *createHcSr04();
