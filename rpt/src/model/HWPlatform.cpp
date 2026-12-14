#include "model/HWPlatform.h"
#include <Arduino.h>
#include "config.h"
#include "kernel/Logger.h"
#include "devices/ButtonImpl.h"
#include "devices/ServoMotorImpl.h"
#include "devices/LightSensorImpl.h"
#include "devices/TempSensorTMP36.h"

HWPlatform::HWPlatform(){
  pButton = new ButtonImpl(BUTTON_PIN);
  pLed = new Led(LED_PIN);
  pMotor = new ServoMotorImpl(SERVO_PIN);
  pPir = new Pir(PIR_SENSOR_PIN);
  pLightSensor = new LightSensorImpl(LIGHT_SENSOR_PIN);
  pTempSensor = new TempSensorTMP36(TEMP_SENSOR_PIN);
}

void HWPlatform::init(){
  pMotor->on();
  Logger.log(F("Calibrating PIR..."));
  pPir->calibrate();
  Logger.log(F("PIR ready"));
}

Button* HWPlatform::getButton(){
  return pButton;
}

Led* HWPlatform::getLed(){
  return pLed;
}

ServoMotor* HWPlatform::getMotor(){
  return pMotor;
}

Pir* HWPlatform::getPir(){
  return pPir;
}

LightSensor* HWPlatform::getLightSensor(){
  return pLightSensor;
}

TempSensor* HWPlatform::getTempSensor(){
  return pTempSensor;
}

// To be checked
void HWPlatform::test(){
  bool btPressed = pButton->isPressed();
  pPir->sync();
  bool detected = pPir->isDetected();
  double light = pLightSensor->getLightIntensity();
  float temp = pTempSensor->getTemperature();

  Logger.log("Button: " + String(btPressed ? "pressed" : "not pressed")
    + " | PIR: " + String(detected ? "detected" : "none")
    + " | Light: " + String(light, 2)
    + " | Temp: " + String(temp, 1));

  pLed->switchOn();
  pMotor->setPosition(DOOR_LOCKED_ANGLE);
  delay(1000);
  pMotor->setPosition(DOOR_UNLOCKED_ANGLE);
  pLed->switchOff();
}
