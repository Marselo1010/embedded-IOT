#include "tasks/DoorTask.h"
#include <Arduino.h>
#include "config.h"
#include "kernel/Logger.h"

DoorTask::DoorTask(ServoMotor* pMotor, Context* pContext):
    pMotor(pMotor), pContext(pContext) {
    setState(DOOR_UNLOCKED);
}

void DoorTask::tick(){
    bool requestLocked = false;
    bool hasRequest = pContext->checkAndClearDoorRequest(requestLocked);

    switch (state) {
        case DOOR_UNLOCKED: {
            if (this->checkAndSetJustEntered()){
                Logger.log(F("[DT] DOOR_UNLOCKED"));
                pMotor->setPosition(DOOR_UNLOCKED_ANGLE);
                pContext->setDoorLocked(false);
            }

            if (hasRequest && requestLocked){
                setState(DOOR_LOCKED);
            }
            break;
        }
        case DOOR_LOCKED: {
            if (this->checkAndSetJustEntered()){
                Logger.log(F("[DT] DOOR_LOCKED"));
                pMotor->setPosition(DOOR_LOCKED_ANGLE);
                pContext->setDoorLocked(true);
            }

            if (hasRequest && !requestLocked){
                setState(DOOR_UNLOCKED);
            }
            break;
        }
    }
}

void DoorTask::setState(int s){
    state = static_cast<State>(s);
    stateTimestamp = millis();
    justEntered = true;
}

long DoorTask::elapsedTimeInState(){
    return millis() - stateTimestamp;
}

bool DoorTask::checkAndSetJustEntered(){
    bool bak = justEntered;
    if (justEntered){
        justEntered = false;
    }
    return bak;
}
