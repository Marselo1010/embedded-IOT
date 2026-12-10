#include "LightSensorImpl.h"
#include "Arduino.h"

LightSensorImpl::LightSensorImpl(int pin){
  this->pin = pin;
}

double LightSensorImpl::getLightIntensity(){
  // ESP32 port: 12-bit ADC (0..4095) instead of the 10-bit AVR one
  int value = analogRead(pin);
  return ((double) value) / 4095.0;
}
