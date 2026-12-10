#ifndef __SERVO_MOTOR_IMPL__
#define __SERVO_MOTOR_IMPL__

#include "ServoMotor.h"
#include <Arduino.h>
// ESP32 port: ServoTimer2 (AVR only) replaced by the ESP32Servo library (Library Manager: "ESP32Servo")
#include <ESP32Servo.h>

class ServoMotorImpl: public ServoMotor {

public:
  ServoMotorImpl(int pin);

  void on();
  bool isOn();
  void setPosition(int angle);
  void off();
    
private:
  int pin; 
  bool _on;
  Servo motor; 
};

#endif
