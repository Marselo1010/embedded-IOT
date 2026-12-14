#ifndef __LIGHT_TASK__
#define __LIGHT_TASK__

#include "kernel/Task.h"
#include "model/Context.h"
#include "devices/Led.h"
#include "devices/Button.h"
#include <Arduino.h>

class LightTask: public Task {

public:
    LightTask(Led* pLed, Button* pButton, Context* pContext);
    void tick();

private:
    void setState(int state);
    long elapsedTimeInState();
    bool checkAndSetJustEntered();

    enum State { LIGHT_OFF, LIGHT_ON } state;
    long stateTimestamp;
    bool justEntered;

    Led* pLed;
    Button* pButton;
    Context* pContext;

    /* previous button level, to react only on the press edge */
    bool wasPressed;
};

#endif
