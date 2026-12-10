#include "ServoMotorImpl.h"

ServoMotorImpl::ServoMotorImpl(int pin){
  this->pin = pin;  
  _on = false;
} 

void ServoMotorImpl::on(){
  motor.setPeriodHertz(50);
  motor.attach(pin, 544, 2400);
  _on = true;
}

bool ServoMotorImpl::isOn(){
  return _on;
}

void ServoMotorImpl::setPosition(int angle){
  // Due to hardware problems, the servo max range is reduced to 170 degrees
  if (angle > 170){
    angle = 170;
  } else if (angle < 0){
    angle = 0;
  }
  motor.write(angle);
}

void ServoMotorImpl::off(){
  _on = false;
  motor.detach();    
}
