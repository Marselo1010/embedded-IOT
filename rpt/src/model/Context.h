#ifndef __CONTEXT__
#define __CONTEXT__

#include <Arduino.h>

/*
 * Shared state between tasks. Every task runs in its own FreeRTOS task,
 * so all accesses are protected by a mutex.
 *
 * - state: the actual state of the room, written by the tasks that own the devices
 * - requests: pending commands (e.g. from MQTT), consumed by LightTask / DoorTask
 */
class Context {

public:
    Context();

    void setLightOn(bool on);
    void setDoorLocked(bool locked);
    void setPresence(bool present);
    void setLightIntensity(double intensity);
    void setTemperature(float temperature);

    bool isLightOn();
    bool isDoorLocked();
    bool isSomebodyPresent();
    double getLightIntensity();
    float getTemperature();

    void requestLight(bool on);
    void requestDoorLocked(bool locked);

    /* return true if a request is pending (its value in the out param) and clear it */
    bool checkAndClearLightRequest(bool& on);
    bool checkAndClearDoorRequest(bool& locked);

private:
    void lock();
    void unlock();

    SemaphoreHandle_t mutex;

    bool lightOn;
    bool doorLocked;
    bool presence;
    double lightIntensity;
    float temperature;

    bool lightRequestPending;
    bool lightRequestValue;
    bool doorRequestPending;
    bool doorRequestValue;
};

#endif
