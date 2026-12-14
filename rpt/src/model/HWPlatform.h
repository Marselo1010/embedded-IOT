#ifndef __HW_PLATFORM__
#define __HW_PLATFORM__

#include "config.h"
#include "devices/Button.h"
#include "devices/Led.h"
#include "devices/ServoMotor.h"
#include "devices/Pir.h"
#include "devices/LightSensor.h"
#include "devices/TempSensor.h"

class HWPlatform {

public:
  HWPlatform();
  void init();
  void test();

  Button* getButton();
  Led* getLed();
  ServoMotor* getMotor();
  Pir* getPir();
  LightSensor* getLightSensor();
  TempSensor* getTempSensor();

private:
  Button* pButton;
  Led* pLed;
  ServoMotor* pMotor;
  Pir* pPir;
  LightSensor* pLightSensor;
  TempSensor* pTempSensor;
};

#endif
