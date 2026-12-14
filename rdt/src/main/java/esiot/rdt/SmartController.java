package esiot.rdt;

import io.vertx.core.AbstractVerticle;

/*
 * "Smart" functionalities of the digital twin, checked periodically (like a task tick):
 * - T1: turn off the light if nobody is in the room for more than T1
 * - T2: turn on the light if somebody is in the room for at least T2 and the light intensity is low
 * - ALARM: if the ALARM mode is active and somebody is detected, the intrusion is notified
 */
public class SmartController extends AbstractVerticle {

    private static final long CHECK_PERIOD = 1000;
    private static final long T1 = 10000;
    private static final long T2 = 5000;
    /* light intensity is normalized in [0, 1] */
    private static final double LOW_LIGHT_THRESHOLD = 0.3;
    /*
     * after a command, wait for the new state from the RPT (published every 2 s)
     * before sending another one
     */
    private static final long COMMAND_COOLDOWN = 3000;

    private final RoomState roomState;
    private final MqttAgent mqttAgent;
    private long lastCommandTime = 0;

    public SmartController(RoomState roomState, MqttAgent mqttAgent) {
        this.roomState = roomState;
        this.mqttAgent = mqttAgent;
    }

    @Override
    public void start() {
        vertx.setPeriodic(CHECK_PERIOD, id -> check());
    }

    private void check() {
        /* no data from the RPT yet */
        if (roomState.getLastUpdate() == 0) {
            return;
        }

        boolean present = roomState.isSomebodyPresent();
        long duration = roomState.getPresenceDuration();
        boolean canSend = System.currentTimeMillis() - lastCommandTime > COMMAND_COOLDOWN;

        if (canSend && !present && roomState.isLightOn()
                && roomState.getEmptyWithLightOnDuration() > T1) {
            System.out.println("[SC] Nobody for more than T1: turning off the light");
            mqttAgent.sendLight(false);
            lastCommandTime = System.currentTimeMillis();
        }

        if (canSend && present && duration >= T2 && !roomState.isLightOn()
                && roomState.getLightIntensity() < LOW_LIGHT_THRESHOLD) {
            System.out.println("[SC] Somebody for at least T2 and low light: turning on the light");
            mqttAgent.sendLight(true);
            lastCommandTime = System.currentTimeMillis();
        }

        if (roomState.isAlarmActive() && present && !roomState.isIntrusionDetected()) {
            System.out.println("[SC] ALARM: somebody detected in the room!");
            roomState.setIntrusionDetected(true);
        }
    }
}
