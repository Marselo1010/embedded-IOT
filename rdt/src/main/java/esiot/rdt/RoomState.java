package esiot.rdt;

import java.util.LinkedList;
import java.util.List;

/*
 * Model of the room (the digital twin).
 * Accessed by different threads (Paho MQTT callback, Vert.x HTTP handlers and timers),
 * so all methods are synchronized.
 */
public class RoomState {

    /* max number of temperature samples kept (RPT publishes every 2 s -> last 5 minutes) */
    private static final int MAX_SIZE = 150;

    private boolean lightOn;
    private float temperature;
    private boolean doorLocked;
    private boolean presence;
    private double lightIntensity;

    /* ALARM mode set from the dashboard */
    private boolean alarmActive;
    /* someone detected while the ALARM mode is active */
    private boolean intrusionDetected;

    /* time of the last presence change, used by the T1/T2 rules */
    private long presenceChangeTime;
    /* time the light was last switched on, so T1 does not turn it off right away */
    private long lightOnTime;
    /* time of the last state received from the RPT */
    private long lastUpdate;

    private final LinkedList<DataPoint> tempHistory = new LinkedList<>();

    public RoomState() {
        this.lightOn = false;
        this.temperature = 0;
        this.doorLocked = false;
        this.presence = false;
        this.lightIntensity = 0;
        this.alarmActive = false;
        this.intrusionDetected = false;
        this.presenceChangeTime = System.currentTimeMillis();
        this.lightOnTime = 0;
        this.lastUpdate = 0;
    }

    public synchronized boolean isLightOn() {
        return lightOn;
    }

    public synchronized void setLightOn(boolean lightOn) {
        if (lightOn && !this.lightOn) {
            this.lightOnTime = System.currentTimeMillis();
        }
        this.lightOn = lightOn;
    }

    /* how long (ms) the room has been empty with the light on: from the latest between presence change and light on */
    public synchronized long getEmptyWithLightOnDuration() {
        return System.currentTimeMillis() - Math.max(presenceChangeTime, lightOnTime);
    }

    public synchronized float getTemperature() {
        return temperature;
    }

    public synchronized void setTemperature(float temperature) {
        this.temperature = temperature;
        tempHistory.addLast(new DataPoint(temperature, System.currentTimeMillis(), "room"));
        if (tempHistory.size() > MAX_SIZE) {
            tempHistory.removeFirst();
        }
    }

    public synchronized boolean isDoorLocked() {
        return doorLocked;
    }

    public synchronized void setDoorLocked(boolean doorLocked) {
        this.doorLocked = doorLocked;
    }

    public synchronized boolean isSomebodyPresent() {
        return presence;
    }

    public synchronized void setPresence(boolean presence) {
        if (this.presence != presence) {
            this.presence = presence;
            this.presenceChangeTime = System.currentTimeMillis();
        }
    }

    /* how long (ms) the current presence state (somebody / nobody) has lasted */
    public synchronized long getPresenceDuration() {
        return System.currentTimeMillis() - presenceChangeTime;
    }

    public synchronized double getLightIntensity() {
        return lightIntensity;
    }

    public synchronized void setLightIntensity(double lightIntensity) {
        this.lightIntensity = lightIntensity;
    }

    public synchronized boolean isAlarmActive() {
        return alarmActive;
    }

    /* turning the ALARM mode off also clears the intrusion */
    public synchronized void setAlarmActive(boolean alarmActive) {
        this.alarmActive = alarmActive;
        if (!alarmActive) {
            this.intrusionDetected = false;
        }
    }

    public synchronized boolean isIntrusionDetected() {
        return intrusionDetected;
    }

    public synchronized void setIntrusionDetected(boolean intrusionDetected) {
        this.intrusionDetected = intrusionDetected;
    }

    public synchronized long getLastUpdate() {
        return lastUpdate;
    }

    public synchronized void setLastUpdate(long lastUpdate) {
        this.lastUpdate = lastUpdate;
    }

    /* copy of the history, from the oldest to the newest sample */
    public synchronized List<DataPoint> getTempHistory() {
        return new LinkedList<>(tempHistory);
    }
}
