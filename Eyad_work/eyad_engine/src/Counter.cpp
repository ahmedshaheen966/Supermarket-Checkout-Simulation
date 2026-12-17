// Counter.cpp  --  Eyad (Engine) -- T6c / T16
#include "Counter.h"
#include "Customer.h"      // Khattab T6b : only getId() is needed, for printing
#include <iostream>

Counter::Counter(int number, CounterType type, int openTime, int breakAfter, int breakDuration)
    : number(number), type(type), openTime(openTime),
      breakAfter(breakAfter), breakDuration(breakDuration),
      state(NOT_OPEN), current(NULL), serviceEnd(-1), breakEnd(-1),
      servedSinceBreak(0)
{
}

// ------------------------------------------------------------------ T16: states

// "open the counters whose Open Time = t"  (>= instead of == so a counter can never be missed)
bool Counter::openIfDue(int t)
{
    if (state != NOT_OPEN || t < openTime)
        return false;
    state = FREE;
    return true;
}

// "End the breaks whose end time = t": the counter is available again in the SAME time step.
bool Counter::endBreakIfDue(int t)
{
    if (state != ON_BREAK || t < breakEnd)
        return false;
    state = FREE;
    return true;
}

// Only a FREE counter can take a customer.
bool Counter::beginService(Customer* c, int finishTime)
{
    if (state != FREE || c == NULL)
        return false;
    current    = c;
    serviceEnd = finishTime;
    state      = BUSY;
    return true;
}

bool Counter::isServiceDue(int t) const
{
    return state == BUSY && t >= serviceEnd;
}

// Finishes the current service and decides FREE or ON_BREAK.
// A customer counts towards "Break After" only here, i.e. only customers that were
// really served (an UNSERVED customer never reaches beginService, so never counts).
Customer* Counter::finishService(int t)
{
    if (state != BUSY)
        return NULL;

    Customer* done = current;
    current    = NULL;
    serviceEnd = -1;
    ++servedSinceBreak;

    if (breakAfter > 0 && servedSinceBreak >= breakAfter) {
        state            = ON_BREAK;
        breakEnd         = t + breakDuration;
        servedSinceBreak = 0;              // the counter starts counting again after the break
    } else {
        state = FREE;
    }
    return done;
}

// ------------------------------------------------------------------ queue / load

int Counter::getLoad() const
{
    int load = line.getCount();
    if (state == BUSY || state == ON_BREAK)
        ++load;
    return load;
}

// ------------------------------------------------------------------ printing

void Counter::printStatus() const
{
    std::cout << "Counter " << number
              << (type == EXPRESS_COUNTER ? " (Express): " : " (Standard): ");
    switch (state) {
        case NOT_OPEN:
            std::cout << "not open yet (opens at t=" << openTime << ")";
            break;
        case FREE:
            std::cout << "free";
            break;
        case BUSY:
            std::cout << "busy with customer " << current->getId()
                      << " until t=" << serviceEnd;
            break;
        case ON_BREAK:
            std::cout << "on break until t=" << breakEnd;
            break;
    }
}
