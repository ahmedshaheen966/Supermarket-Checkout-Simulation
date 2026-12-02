#ifndef COUNTER_H
#define COUNTER_H

#include "LinkedQueue.h"
#include "Customer.h"

enum CounterType { COUNTER_EXPRESS, COUNTER_STANDARD };
enum CounterState { COUNTER_NOT_OPEN, COUNTER_FREE, COUNTER_BUSY, COUNTER_ON_BREAK };

// A checkout counter with its own FIFO queue of Regular customers.
class Counter
{
private:
    int number;                     // 1-based
    CounterType type;
    int openTime;
    int breakAfter;                 // customers served before a break
    int breakDuration;

    CounterState state;
    Customer* current;              // customer in service (shared, not owned)
    int busyUntil;                  // finish time of the current service
    int breakUntil;
    int servedSinceBreak;
    int totalServed;
    LinkedQueue<Customer*> queue;

public:
    Counter(int number, CounterType type, int openTime, int breakAfter, int breakDuration);

    int getNumber() const { return number; }
    CounterType getType() const { return type; }
    int getOpenTime() const { return openTime; }
    int getBreakAfter() const { return breakAfter; }
    int getBreakDuration() const { return breakDuration; }
    CounterState getState() const { return state; }
    Customer* getCurrentCustomer() const { return current; }
    int getBusyUntil() const { return busyUntil; }
    int getBreakUntil() const { return breakUntil; }
    int getServedSinceBreak() const { return servedSinceBreak; }
    int getTotalServed() const { return totalServed; }
    LinkedQueue<Customer*>& getQueue() { return queue; }
    const LinkedQueue<Customer*>& getQueue() const { return queue; }

    bool isAvailable() const { return state == COUNTER_FREE; }

    // Load = waiting customers + 1 if busy or on break (used when a Regular customer joins).
    int getLoad() const
    {
        return queue.size() + ((state == COUNTER_BUSY || state == COUNTER_ON_BREAK) ? 1 : 0);
    }

    // Simple state transitions (the decisions about WHEN to call them belong to checkpoint 2).
    void open() { state = COUNTER_FREE; }
    void startService(Customer* c, int finishTime);
    Customer* finishService();      // frees the counter, returns the customer
    bool breakDue() const { return breakAfter > 0 && servedSinceBreak >= breakAfter; }
    void startBreak(int endTime);
    void endBreak();
};

#endif
