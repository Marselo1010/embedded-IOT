package esiot.rdt;

import org.eclipse.paho.client.mqttv3.*;

import io.vertx.core.json.JsonObject;

/*
 * MQTT side of the digital twin:
 * - subscribes the RPT state topic and updates the RoomState
 * - publishes commands for the RPT on the command topic
 *
 * Messages (JSON):
 * - state   (RPT -> RDT): {"temperature":22.4,"light":"on","door":"locked","presence":true,"lightIntensity":0.31}
 * - command (RDT -> RPT): {"light":"on"|"off"} or {"door":"locked"|"unlocked"}
 */
public class MqttAgent {

    private static final String BROKER = "tcp://broker.mqtt-dashboard.com";
    private static final String BASE_TOPIC = "esiot-2026/room-twin-GM-AP";
    private static final String STATE_TOPIC = BASE_TOPIC + "/state";
    private static final String CMD_TOPIC = BASE_TOPIC + "/cmd";

    private final RoomState roomState;
    private MqttClient client;

    public MqttAgent(RoomState roomState) {
        this.roomState = roomState;
    }

    public void start() throws MqttException {
        String clientId = "esiot-2026-rdt-" + System.currentTimeMillis();
        client = new MqttClient(BROKER, clientId);

        // Callback to handle the incoming messages
        client.setCallback(new MqttCallback() {
            @Override
            public void connectionLost(Throwable cause) {
                System.out.println("[MQTT] Connection lost! " + cause.getMessage());
            }

            @Override
            public void messageArrived(String topic, MqttMessage message) {
                handleState(new String(message.getPayload()));
            }

            @Override
            public void deliveryComplete(IMqttDeliveryToken token) {
                // Not used
            }
        });

        client.connect();
        client.subscribe(STATE_TOPIC, 1);
        System.out.println("[MQTT] Connected, subscribed to topic: " + STATE_TOPIC);
    }

    /* updates the RoomState with a state message coming from the RPT */
    private void handleState(String payload) {
        try {
            JsonObject json = new JsonObject(payload);
            roomState.setTemperature(json.getDouble("temperature").floatValue());
            roomState.setLightOn("on".equals(json.getString("light")));
            roomState.setDoorLocked("locked".equals(json.getString("door")));
            roomState.setPresence(json.getBoolean("presence"));
            roomState.setLightIntensity(json.getDouble("lightIntensity"));
            roomState.setLastUpdate(System.currentTimeMillis());
        } catch (Exception e) {
            System.out.println("[MQTT] Invalid state message: " + payload);
        }
    }

    public void sendLight(boolean on) {
        publish(new JsonObject().put("light", on ? "on" : "off").encode());
    }

    public void sendDoorLocked(boolean locked) {
        publish(new JsonObject().put("door", locked ? "locked" : "unlocked").encode());
    }

    private void publish(String payload) {
        try {
            MqttMessage message = new MqttMessage(payload.getBytes());
            /*
             * Setting the Quality of Service (QoS) - from sender to broker:
             * - 0: at most once (minimum)
             * - 1: at least once
             * - 2: exactly once (maximum)
             */
            message.setQos(1);
            client.publish(CMD_TOPIC, message);
            System.out.println("[MQTT] Published command: " + payload);
        } catch (MqttException e) {
            System.out.println("[MQTT] Publish failed: " + e.getMessage());
        }
    }
}
