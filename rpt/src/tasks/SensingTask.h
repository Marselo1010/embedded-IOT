#ifndef __SENSING_TASK__
#define __SENSING_TASK__

#include "kernel/Task.h"
#include "model/Context.h"
#include "devices/Pir.h"
#include "devices/LightSensor.h"
#include "devices/TempSensor.h"
#include <Arduino.h>

class SensingTask: public Task {

public:
    SensingTask(Pir* pPir, LightSensor* pLightSensor, TempSensor* pTempSensor, Context* pContext);
    void tick();

private:
    void setState(int state);
    long elapsedTimeInState();
    bool checkAndSetJustEntered();

    enum State { SENSING } state;
    long stateTimestamp;
    bool justEntered;

    Pir* pPir;
    LightSensor* pLightSensor;
    TempSensor* pTempSensor;
    Context* pContext;
};

#endif
