#include "tasks/SensingTask.h"
#include <Arduino.h>
#include "config.h"
#include "kernel/Logger.h"

SensingTask::SensingTask(Pir* pPir, LightSensor* pLightSensor, TempSensor* pTempSensor, Context* pContext):
    pPir(pPir), pLightSensor(pLightSensor), pTempSensor(pTempSensor), pContext(pContext) {
    setState(SENSING);
}

void SensingTask::tick(){
    switch (state) {
        case SENSING: {
            if (this->checkAndSetJustEntered()){
                Logger.log(F("[ST] SENSING"));
            }

            pPir->sync();
            pContext->setPresence(pPir->isDetected());
            pContext->setLightIntensity(pLightSensor->getLightIntensity());
            pContext->setTemperature(pTempSensor->getTemperature());
            break;
        }
    }
}

void SensingTask::setState(int s){
    state = static_cast<State>(s);
    stateTimestamp = millis();
    justEntered = true;
}

long SensingTask::elapsedTimeInState(){
    return millis() - stateTimestamp;
}

bool SensingTask::checkAndSetJustEntered(){
    bool bak = justEntered;
    if (justEntered){
        justEntered = false;
    }
    return bak;
}
