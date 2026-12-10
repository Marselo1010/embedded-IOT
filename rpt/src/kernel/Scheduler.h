#ifndef __SCHEDULER__
#define __SCHEDULER__

#include "Task.h"

#define MAX_TASKS 10
#define DEFAULT_STACK_SIZE 4096

/*
 * ESP32 port of the assignment-2 Scheduler: same API (init/addTask), but each
 * Task runs in its own FreeRTOS task, ticked every getPeriod() ms via vTaskDelayUntil.
 * The cooperative Timer1-based loop (AVR only) is no longer needed: schedule() does nothing.
 * Tasks run concurrently -> shared state must be protected (mutex) by the caller.
 */
class Scheduler {

  int nTasks;
  Task* taskList[MAX_TASKS];

public:
  void init(int basePeriod);
  virtual bool addTask(Task* task, const char* name, int priority = 1, int core = 1,
                       int stackSize = DEFAULT_STACK_SIZE);
  virtual void schedule();
};

#endif
