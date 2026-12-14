#ifndef __COMM_TASK__
#define __COMM_TASK__

#include "kernel/Task.h"
#include "model/Context.h"
#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

/*
 * Twinning with the RDT via MQTT (based on lab-11 esp-mqtt example):
 * - publishes the room state (JSON) on MQTT_STATE_TOPIC
 * - receives commands (JSON) on MQTT_CMD_TOPIC and forwards them to the Context
 */
class CommTask: public Task {

public:
    CommTask(Context* pContext);
    void tick();

private:
    void setState(int state);
    long elapsedTimeInState();
    bool checkAndSetJustEntered();

    void setupWifi();
    void reconnect();
    void publishState();
    static void callback(char* topic, byte* payload, unsigned int length);

    enum State { DISCONNECTED, CONNECTED } state;
    long stateTimestamp;
    bool justEntered;

    /* static because it is used by the static MQTT callback */
    static Context* pContext;

    WiFiClient espClient;
    PubSubClient client;
    unsigned long lastMsgTime;
};

#endif
