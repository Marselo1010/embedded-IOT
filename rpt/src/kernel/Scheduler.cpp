#include "Scheduler.h"
#include <Arduino.h>

static void taskRunner(void* param){
  Task* task = static_cast<Task*>(param);
  TickType_t lastWake = xTaskGetTickCount();
  TickType_t period = pdMS_TO_TICKS(task->getPeriod());
  if (period == 0){
    period = 1;
  }
  for (;;){
    task->tick();
    vTaskDelayUntil(&lastWake, period);
  }
}

bool Scheduler::addTask(Task* task, const char* name, int priority, int core, int stackSize){
  if (task == nullptr){
    return false;
  }
  return xTaskCreatePinnedToCore(taskRunner, name, stackSize, task, priority, NULL, core) == pdPASS;
}
