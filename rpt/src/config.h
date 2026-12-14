#ifndef __CONFIG__
#define __CONFIG__

/* HW pins */
#define LIGHT_SENSOR_PIN 34
#define TEMP_SENSOR_PIN 35
#define BUTTON_PIN 18
#define LED_PIN 25
#define PIR_SENSOR_PIN 27
#define SERVO_PIN 26

/* servo angles for the door */
#define DOOR_UNLOCKED_ANGLE 0
#define DOOR_LOCKED_ANGLE 90

/* task periods (ms) */
#define LIGHT_TASK_PERIOD 50
#define DOOR_TASK_PERIOD 100
#define SENSING_TASK_PERIOD 500
#define COMM_TASK_PERIOD 100

/* WiFi */
#define WIFI_SSID "iPhone di Giallug"
#define WIFI_PASSWORD "00000000"

/* MQTT */
#define MQTT_SERVER "broker.mqtt-dashboard.com" // MQTT server address
#define MQTT_PORT 1883
#define MQTT_CLIENT_PREFIX "esiot-2026-rpt-"
#define MQTT_RETRY_DELAY 5000
/* unique base topic: the public broker is shared with other groups */
#define MQTT_BASE_TOPIC "esiot-2026/room-twin-GM-AP"
#define MQTT_STATE_TOPIC MQTT_BASE_TOPIC "/state"
#define MQTT_CMD_TOPIC MQTT_BASE_TOPIC "/cmd"
#define STATE_PUBLISH_PERIOD 2000


#endif
