#ifndef __DOOR_TASK__
#define __DOOR_TASK__

#include "kernel/Task.h"
#include "model/Context.h"
#include "devices/ServoMotor.h"
#include <Arduino.h>

class DoorTask: public Task {

public:
    DoorTask(ServoMotor* pMotor, Context* pContext);
    void tick();

private:
    void setState(int state);
    long elapsedTimeInState();
    bool checkAndSetJustEntered();

    enum State { DOOR_UNLOCKED, DOOR_LOCKED } state;
    long stateTimestamp;
    bool justEntered;

    ServoMotor* pMotor;
    Context* pContext;
};

#endif
