#include "Counter.h"

Counter::Counter(int number, CounterType type, int openTime, int breakAfter, int breakDuration)
    : number(number), type(type), openTime(openTime), breakAfter(breakAfter),
      breakDuration(breakDuration), state(COUNTER_NOT_OPEN), current(nullptr),
      busyUntil(0), breakUntil(0), servedSinceBreak(0), totalServed(0)
{
}

void Counter::startService(Customer* c, int finishTime)
{
    current = c;
    busyUntil = finishTime;
    state = COUNTER_BUSY;
}

Customer* Counter::finishService()
{
    Customer* done = current;
    current = nullptr;
    state = COUNTER_FREE;
    servedSinceBreak++;
    totalServed++;
    return done;
}

void Counter::startBreak(int endTime)
{
    state = COUNTER_ON_BREAK;
    breakUntil = endTime;
    servedSinceBreak = 0;
}

void Counter::endBreak()
{
    state = COUNTER_FREE;
}
