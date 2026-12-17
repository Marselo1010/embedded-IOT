#include <Arduino.h>
#include "config.h"
#include "kernel/Scheduler.h"
#include "kernel/Logger.h"
#include "kernel/MsgService.h"
#include "model/HWPlatform.h"
#include "model/Context.h"
#include "tasks/TestHWTask.h"
#include "tasks/LightTask.h"
#include "tasks/DoorTask.h"
#include "tasks/SensingTask.h"
#include "tasks/CommTask.h"

#define COMM_TASK_STACK_SIZE 8192

// #define __TESTING_HW__

Scheduler sched;

HWPlatform* pHWPlatform;
Context* pContext;

void setup() {
  MsgService.init();

  Logger.log(":::::: Room Physical Twin ::::::");

  pHWPlatform = new HWPlatform();
  pHWPlatform->init();

#ifndef __TESTING_HW__
  pContext = new Context();

  Task* pSensingTask = new SensingTask(
    pHWPlatform->getPir(), pHWPlatform->getLightSensor(),
    pHWPlatform->getTempSensor(), pContext
  );
  pSensingTask->init(SENSING_TASK_PERIOD);

  Task* pLightTask = new LightTask(pHWPlatform->getLed(), pHWPlatform->getButton(), pContext);
  pLightTask->init(LIGHT_TASK_PERIOD);

  Task* pDoorTask = new DoorTask(pHWPlatform->getMotor(), pContext);
  pDoorTask->init(DOOR_TASK_PERIOD);

  sched.addTask(pSensingTask, "sensing");
  sched.addTask(pLightTask, "light");
  Task* pCommTask = new CommTask(pContext);
  pCommTask->init(COMM_TASK_PERIOD);

  sched.addTask(pDoorTask, "door");
  sched.addTask(pCommTask, "comm", 1, 1, COMM_TASK_STACK_SIZE);
#endif

#ifdef __TESTING_HW__
  Task* pTestHWTask = new TestHWTask(pHWPlatform);
  pTestHWTask->init(2000);
  sched.addTask(pTestHWTask, "testHW");
#endif
}

void loop() {
  // all the work is done by the FreeRTOS tasks: free the Arduino loop task
  vTaskDelete(NULL);
}
