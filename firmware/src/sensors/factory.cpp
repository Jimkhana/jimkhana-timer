// Picks the driver selected by JK_SENSOR in config.h. All drivers are
// compiled in every build (so a broken one is caught by any build), the
// linker drops the ones that are not used.
#include "config.h"
#include "sensor.h"

GateSensor *createSensor() {
#if JK_SENSOR == SENSOR_BEAM
  return createBeam();
#elif JK_SENSOR == SENSOR_TFMINI
  return createTfmini();
#elif JK_SENSOR == SENSOR_TFLUNA
  return createTfluna();
#elif JK_SENSOR == SENSOR_VL53L1X
  return createVl53l1x();
#elif JK_SENSOR == SENSOR_HCSR04
  return createHcSr04();
#else
#error "Unknown JK_SENSOR, see include/config.h"
#endif
}
