#ifndef __LIGHTSENSOR_IMPL__
#define __LIGHTSENSOR_IMPL__

#include "LightSensor.h"

class LightSensorImpl: public LightSensor {

public: 
  LightSensorImpl(int pin);
  /* normalized light intensity in [0, 1] */
  double getLightIntensity();
  
private:
  int pin;
};

#endif
