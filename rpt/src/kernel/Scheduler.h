#ifndef __SCHEDULER__
#define __SCHEDULER__

#include "Task.h"

#define MAX_TASKS 10
#define DEFAULT_STACK_SIZE 4096

/*
 * Each task runs in its own FreeRTOS task, ticked every getPeriod() ms.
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
