#ifndef __TEMP_SENSOR_TMP36__
#define __TEMP_SENSOR_TMP36__

#include "TempSensor.h"

// Needs 3.3V power supply, not 5V, otherwise it will be damaged.
class TempSensorTMP36: public TempSensor {
public:
  TempSensorTMP36(int p);
  virtual float getTemperature();
private:
  int pin;
};


#endif
