#include "tasks/CommTask.h"
#include <Arduino.h>
#include <ArduinoJson.h>
#include "config.h"
#include "kernel/Logger.h"

#define MSG_BUFFER_SIZE 160

Context* CommTask::pContext = nullptr;

CommTask::CommTask(Context* pContext): client(espClient) {
    CommTask::pContext = pContext;
    lastMsgTime = 0;
    randomSeed(micros());
    client.setServer(MQTT_SERVER, MQTT_PORT);
    client.setCallback(CommTask::callback);
    setState(DISCONNECTED);
}

/*
 * The blocking calls (setupWifi, reconnect) only block this FreeRTOS task:
 * the other tasks keep running.
 */
void CommTask::tick(){
    switch (state) {
        case DISCONNECTED: {
            if (this->checkAndSetJustEntered()){
                Logger.log(F("[CT] DISCONNECTED"));
            }
            if (WiFi.status() != WL_CONNECTED){
                setupWifi();
            }
            reconnect();
            setState(CONNECTED);
            break;
        }
        case CONNECTED: {
            if (this->checkAndSetJustEntered()){
                Logger.log(F("[CT] CONNECTED"));
            }
            if (!client.connected()){
                setState(DISCONNECTED);
                break;
            }
            client.loop();

            unsigned long now = millis();
            if (now - lastMsgTime > STATE_PUBLISH_PERIOD){
                lastMsgTime = now;
                publishState();
            }
            break;
        }
    }
}

void CommTask::setupWifi(){
    Logger.log(String("Connecting to ") + WIFI_SSID);
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    while (WiFi.status() != WL_CONNECTED){
        delay(500);
    }
    Logger.log("WiFi connected, IP address: " + WiFi.localIP().toString());
}

void CommTask::reconnect(){
    // Loop until we're reconnected
    while (!client.connected()){
        Logger.log(F("Attempting MQTT connection..."));

        // Create a random client ID
        String clientId = String(MQTT_CLIENT_PREFIX) + String(random(0xffff), HEX);

        // Attempt to connect
        if (client.connect(clientId.c_str())){
            Logger.log(F("connected"));
            client.subscribe(MQTT_CMD_TOPIC);
        } else {
            Logger.log("failed, rc=" + String(client.state()) + " try again in 5 seconds");
            // Wait 5 seconds before retrying
            delay(MQTT_RETRY_DELAY);
        }
    }
}

/* {"temperature":22.4,"light":"on","door":"locked","presence":true,"lightIntensity":0.31} */
void CommTask::publishState(){
    JsonDocument doc;
    doc["temperature"] = pContext->getTemperature();
    doc["light"] = pContext->isLightOn() ? "on" : "off";
    doc["door"] = pContext->isDoorLocked() ? "locked" : "unlocked";
    doc["presence"] = pContext->isSomebodyPresent();
    doc["lightIntensity"] = pContext->getLightIntensity();

    char msg[MSG_BUFFER_SIZE];
    serializeJson(doc, msg, MSG_BUFFER_SIZE);
    client.publish(MQTT_STATE_TOPIC, msg);
}

/*
 * MQTT subscribing callback (called inside client.loop()).
 * Expected payloads: {"light":"on"|"off"} or {"door":"locked"|"unlocked"}
 */
void CommTask::callback(char* topic, byte* payload, unsigned int length){
    Logger.log(String("Message arrived on [") + topic + "] txt: " + String((char*)payload, length));

    JsonDocument doc;
    if (deserializeJson(doc, payload, length)){
        Logger.log(F("Invalid JSON"));
        return;
    }

    if (doc["light"].is<const char*>()){
        pContext->requestLight(doc["light"] == "on");
    }
    if (doc["door"].is<const char*>()){
        pContext->requestDoorLocked(doc["door"] == "locked");
    }
}

void CommTask::setState(int s){
    state = static_cast<State>(s);
    stateTimestamp = millis();
    justEntered = true;
}

long CommTask::elapsedTimeInState(){
    return millis() - stateTimestamp;
}

bool CommTask::checkAndSetJustEntered(){
    bool bak = justEntered;
    if (justEntered){
        justEntered = false;
    }
    return bak;
}
