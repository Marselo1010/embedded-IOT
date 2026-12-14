#include "tasks/LightTask.h"
#include <Arduino.h>
#include "config.h"
#include "kernel/Logger.h"

LightTask::LightTask(Led* pLed, Button* pButton, Context* pContext):
    pLed(pLed), pButton(pButton), pContext(pContext) {
    wasPressed = false;
    setState(LIGHT_OFF);
}

void LightTask::tick(){
    bool pressed = pButton->isPressed();
    bool clicked = pressed && !wasPressed;
    wasPressed = pressed;

    bool requestOn = false;
    bool hasRequest = pContext->checkAndClearLightRequest(requestOn);

    switch (state) {
        case LIGHT_OFF: {
            if (this->checkAndSetJustEntered()){
                Logger.log(F("[LT] LIGHT_OFF"));
                pLed->switchOff();
                pContext->setLightOn(false);
            }

            if (clicked || (hasRequest && requestOn)){
                setState(LIGHT_ON);
            }
            break;
        }
        case LIGHT_ON: {
            if (this->checkAndSetJustEntered()){
                Logger.log(F("[LT] LIGHT_ON"));
                pLed->switchOn();
                pContext->setLightOn(true);
            }

            if (clicked || (hasRequest && !requestOn)){
                setState(LIGHT_OFF);
            }
            break;
        }
    }
}

void LightTask::setState(int s){
    state = static_cast<State>(s);
    stateTimestamp = millis();
    justEntered = true;
}

long LightTask::elapsedTimeInState(){
    return millis() - stateTimestamp;
}

bool LightTask::checkAndSetJustEntered(){
    bool bak = justEntered;
    if (justEntered){
        justEntered = false;
    }
    return bak;
}
