#ifndef __TASK__
#define __TASK__

/*
 * Periodic task: tick() is called every getPeriod() ms
 * by the FreeRTOS task created in Scheduler::addTask().
 */
class Task {

public:
  virtual ~Task() {}

  virtual void init(int period){
    myPeriod = period;
  }

  virtual void tick() = 0;

  int getPeriod(){
    return myPeriod;
  }

private:
  int myPeriod = 0;
};

#endif
