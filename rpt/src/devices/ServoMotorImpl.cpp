#include "ServoMotorImpl.h"

// Standard hobby servo: 50 Hz signal (20 ms period), pulse width 544..2400 us
#define SERVO_FREQ_HZ      50
#define SERVO_RESOLUTION   14
#define SERVO_PERIOD_US    20000
#define SERVO_MIN_PULSE_US 544
#define SERVO_MAX_PULSE_US 2400

ServoMotorImpl::ServoMotorImpl(int pin){
  this->pin = pin;
  _on = false;
}

void ServoMotorImpl::on(){
  _on = ledcAttach(pin, SERVO_FREQ_HZ, SERVO_RESOLUTION);
}

bool ServoMotorImpl::isOn(){
  return _on;
}

void ServoMotorImpl::setPosition(int angle){
  if (!_on){
    return;
  }
  // Due to hardware problems, the servo max range is reduced to 170 degrees
  if (angle > 170){
    angle = 170;
  } else if (angle < 0){
    angle = 0;
  }
  uint32_t pulseUs = map(angle, 0, 180, SERVO_MIN_PULSE_US, SERVO_MAX_PULSE_US);
  uint32_t maxDuty = (1u << SERVO_RESOLUTION) - 1;
  uint32_t duty = (pulseUs * maxDuty) / SERVO_PERIOD_US;
  ledcWrite(pin, duty);
}

void ServoMotorImpl::off(){
  _on = false;
  ledcDetach(pin);
}
