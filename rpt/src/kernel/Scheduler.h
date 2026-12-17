#ifndef __SCHEDULER__
#define __SCHEDULER__

#include "Task.h"

#define DEFAULT_STACK_SIZE 4096

/*
 * Scheduling is delegated to FreeRTOS: addTask() wraps each Task
 * in its own FreeRTOS task, ticked every getPeriod() ms.
 * Tasks run concurrently -> shared state must be protected (mutex) by the caller.
 */
class Scheduler {

public:
  bool addTask(Task* task, const char* name, int priority = 1, int core = 1,
               int stackSize = DEFAULT_STACK_SIZE);
};

#endif
