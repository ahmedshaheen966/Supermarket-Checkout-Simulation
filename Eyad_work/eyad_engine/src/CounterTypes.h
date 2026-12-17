// CounterTypes.h  --  Eyad (Engine) -- T6c / T16
// Small enums shared by Config, Counter, Simulator and the other modules.
// Kept in their own header so Config.h does not have to include the queue templates.
#ifndef COUNTER_TYPES_H
#define COUNTER_TYPES_H

// "TYP" column of a counter line in the input file: E or S.
enum CounterType {
    EXPRESS_COUNTER,    // scans each item faster (PE), preferred for Express customers
    STANDARD_COUNTER    // scans each item slower (PS)
};

// T16: the four states of a counter (see the diagram in Counter.h).
enum CounterState {
    NOT_OPEN,   // open time not reached yet
    FREE,       // open, idle, not on a break  -> the only state that can take a customer
    BUSY,       // serving a customer until its finish time
    ON_BREAK    // resting until its break end time
};

#endif
