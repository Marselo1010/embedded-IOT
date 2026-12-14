#include "model/Context.h"

Context::Context() {
    mutex = xSemaphoreCreateMutex();
    lightOn = false;
    doorLocked = false;
    presence = false;
    lightIntensity = 0.0;
    temperature = 0.0;
    lightRequestPending = false;
    lightRequestValue = false;
    doorRequestPending = false;
    doorRequestValue = false;
}

void Context::lock(){
    xSemaphoreTake(mutex, portMAX_DELAY);
}

void Context::unlock(){
    xSemaphoreGive(mutex);
}

void Context::setLightOn(bool on){
    lock();
    lightOn = on;
    unlock();
}

void Context::setDoorLocked(bool locked){
    lock();
    doorLocked = locked;
    unlock();
}

void Context::setPresence(bool present){
    lock();
    presence = present;
    unlock();
}

void Context::setLightIntensity(double intensity){
    lock();
    lightIntensity = intensity;
    unlock();
}

void Context::setTemperature(float t){
    lock();
    temperature = t;
    unlock();
}

bool Context::isLightOn(){
    lock();
    bool res = lightOn;
    unlock();
    return res;
}

bool Context::isDoorLocked(){
    lock();
    bool res = doorLocked;
    unlock();
    return res;
}

bool Context::isSomebodyPresent(){
    lock();
    bool res = presence;
    unlock();
    return res;
}

double Context::getLightIntensity(){
    lock();
    double res = lightIntensity;
    unlock();
    return res;
}

float Context::getTemperature(){
    lock();
    float res = temperature;
    unlock();
    return res;
}

void Context::requestLight(bool on){
    lock();
    lightRequestPending = true;
    lightRequestValue = on;
    unlock();
}

void Context::requestDoorLocked(bool locked){
    lock();
    doorRequestPending = true;
    doorRequestValue = locked;
    unlock();
}

bool Context::checkAndClearLightRequest(bool& on){
    lock();
    bool pending = lightRequestPending;
    if (pending){
        on = lightRequestValue;
        lightRequestPending = false;
    }
    unlock();
    return pending;
}

bool Context::checkAndClearDoorRequest(bool& locked){
    lock();
    bool pending = doorRequestPending;
    if (pending){
        locked = doorRequestValue;
        doorRequestPending = false;
    }
    unlock();
    return pending;
}
