#include "Scheduler.h"
#include <Arduino.h>

static void taskRunner(void* param){
  Task* task = static_cast<Task*>(param);
  TickType_t lastWake = xTaskGetTickCount();
  for (;;){
    if (task->isActive()){
      task->tick();
      if (!task->isPeriodic() && task->isCompleted()){
        task->setActive(false);
      }
    }
    // aperiodic tasks are polled with a minimal 1-tick period to avoid starving the CPU
    TickType_t period = task->isPeriodic() ? pdMS_TO_TICKS(task->getPeriod()) : 1;
    vTaskDelayUntil(&lastWake, period > 0 ? period : 1);
  }
}

void Scheduler::init(int basePeriod){
  // basePeriod kept for API compatibility with the cooperative scheduler
  nTasks = 0;
}

bool Scheduler::addTask(Task* task, const char* name, int priority, int core, int stackSize){
  if (task == nullptr || nTasks >= MAX_TASKS){
    return false;
  }
  BaseType_t res = xTaskCreatePinnedToCore(taskRunner, name, stackSize, task, priority, NULL, core);
  if (res != pdPASS){
    return false;
  }
  taskList[nTasks++] = task;
  return true;
}

void Scheduler::schedule(){
  // nothing to do: FreeRTOS schedules the tasks
  vTaskDelay(pdMS_TO_TICKS(1000));
}
