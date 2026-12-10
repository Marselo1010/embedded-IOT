# Assignment 03 - Room Digital Twin

Legenda: **[prof]** = dai lab del prof, **[radar]** = dal nostro assignment 2 (Radar_Embedded-main), portato su ESP32 dove serve, **[TODO]** = da scrivere noi.

```
assignment-03/
├── rpt/                              # Room Physical Twin - ESP32-S3-DevKitC-1, PlatformIO (come l'assignment 2)
│   ├── platformio.ini                [ok]   board esp32-s3-devkitc-1 + lib PubSubClient, ESP32Servo, ArduinoJson
│   └── src/                          # src/ è nell'include path: "kernel/Task.h", "devices/Led.h", "config.h"
│       ├── main.cpp                  [TODO] setup(): MsgService/Logger, HWPlatform, WiFi+MQTT, sched.addTask(...)
│       ├── config.h                  [TODO] pin, SSID/password, broker, topic MQTT, T1/T2, periodi task
│       ├── kernel/
│       │   ├── Task.h                [radar] classe base con tick()/init(period), invariata
│       │   ├── Scheduler.h/.cpp      [radar] porting FreeRTOS: stessa API, ogni Task gira in un task RTOS (vTaskDelayUntil)
│       │   ├── MsgService.h/.cpp     [radar] seriale a messaggi, invariato (debug da monitor seriale)
│       │   └── Logger.h/.cpp         [radar] log con prefisso "lo:" (aggiunta l'istanza globale Logger che mancava)
│       ├── devices/
│       │   ├── Light.h Led.h/.cpp                         [radar]
│       │   ├── Button.h ButtonImpl.h/.cpp                 [radar]  (pulsante luce)
│       │   ├── TempSensor.h TempSensorTMP36.h/.cpp        [radar]  porting ESP32: analogReadMilliVolts
│       │   ├── LightSensor.h LightSensorImpl.h/.cpp       [radar]  porting ESP32: ADC 12 bit
│       │   ├── ServoMotor.h ServoMotorImpl.h/.cpp         [radar]  porting ESP32: libreria ESP32Servo
│       │   ├── PresenceSensor.h                           [radar]  solo interfaccia
│       │   └── Pir.h / Pir.cpp                            [TODO]   implementazione di PresenceSensor
│       ├── model/
│       │   ├── HWPlatform.h/.cpp     [TODO] stesso pattern del radar, con i device della stanza + test()
│       │   └── Context.h/.cpp        [TODO] stato condiviso tra task (temp, luce, porta, presenza, alarm, comandi), con mutex
│       ├── comm/
│       │   └── MqttAgent.h/.cpp      [TODO] WiFi + PubSubClient: publish stato, subscribe comandi (base: _ref/esp-mqtt)
│       └── tasks/
│           ├── TestHWTask.h/.cpp     [radar] invariato, chiama HWPlatform::test()
│           ├── LightTask.h/.cpp      [TODO] FSM luce (pulsante, comandi remoti, regole T1/T2 se fatte lato RPT)
│           ├── DoorTask.h/.cpp       [TODO] FSM porta (LOCKED/UNLOCKED, servo)
│           ├── SensingTask.h/.cpp    [TODO] lettura temperatura, luminosità, PIR -> Context
│           └── CommTask.h/.cpp       [TODO] loop MQTT (client.loop, reconnect, publish periodico)
├── rdt/                              # Room Digital Twin Service - Java 17, Maven, Vert.x 4.2.6
│   ├── pom.xml                       [prof] pom di lab-11 mqtt-backend (Paho + vertx-mqtt + vertx-web) + exec plugin
│   └── src/main/java/esiot/rdt/
│       ├── MQTTBroker.java           [prof] broker MQTT locale Vert.x (alternativa a broker.mqtt-dashboard.com)
│       ├── RunBackend.java           [prof] main, da estendere con il deploy dei nuovi verticle
│       ├── DataService.java          [prof] REST /api/data: base da cui ricavare l'API HTTP del DT
│       ├── DataPoint.java            [prof] riusabile per lo storico temperatura
│       ├── TestBackend.java          [prof] client di prova HTTP
│       ├── RoomState.java            [TODO] modello del DT (temp, luce, porta, presenza, alarm)
│       ├── MqttAgent.java            [TODO] client Paho: subscribe stato RPT, publish comandi (base: _ref/java-mqtt-clients)
│       ├── RoomHttpService.java      [TODO] API HTTP: GET stato/storico, POST light/door/alarm (+ CORS per rdb)
│       └── SmartController.java      [TODO] regole T1/T2 (vertx.setPeriodic) + notifica ALARM
├── rdb/                              # Room Digital Twin Dashboard - web statica
│   ├── index.html                    [TODO]
│   ├── style.css                     [TODO]
│   └── app.js                        [TODO] polling/fetch verso rdt, grafico storico temperatura (es. Chart.js da CDN)
├── doc/
│   ├── report.md                     [TODO] FSM dei sottosistemi, schema breadboard, link video
│   └── img/                          [TODO] diagrammi FSM, schema breadboard (es. Fritzing/Wokwi)
└── _ref/                             # esempi del prof solo come riferimento: ESCLUDERE dallo zip
    ├── esp-mqtt/                     lab-11 (WiFi + PubSubClient)
    ├── esp-freertos-tasks/           lab-10 esp-example-01 (xTaskCreatePinnedToCore)
    ├── esp-gpio-interrupts/          lab-10 (ISR su ESP32, utile per il pulsante)
    └── java-mqtt-clients/            lab-11 SimplePublisher/SimpleSubscriber (Paho)
```

## Build rpt
Le librerie sono in `lib_deps` di `platformio.ini`, quindi PlatformIO le scarica da solo: `pio run -t upload && pio device monitor`.

Non usati dal radar: `Pot`, `Sonar`, `ProximitySensor`, `DisplayTask`/LCD (non servono in questo assignment), `ServoTimer2` (solo AVR) e la console Java seriale (jssc), sostituita da MQTT/HTTP.

## Avvio rdt
```
cd rdt
mvn compile exec:java                                   # RunBackend (HTTP :8080)
mvn compile exec:java -Dexec.mainClass=esiot.rdt.MQTTBroker   # broker locale :1883 (opzionale)
```

## Zip di consegna
`assignment-03.zip` con solo `rpt/ rdt/ rdb/ doc/` (niente `_ref/`, niente `rdt/target/`).
