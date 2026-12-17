// Counter.h  --  Eyad (Engine) -- T6c (class) + T16 (states and breaks)
//
// One checkout counter. It knows ITS OWN data, its own state machine and its own
// line of Regular customers. It does not know about the simulation clock, products
// or statistics: the Simulator tells it what time it is.
//
//                 openIfDue(t)              beginService(c, finish)
//   NOT_OPEN ----------------------> FREE -----------------------------> BUSY
//                                     ^  ^                                 |
//                                     |  |   finishService(t)             |
//                                     |  +--------------------------------+  (break NOT due)
//                       endBreakIfDue |                                    |
//                                     |        finishService(t)            |
//                                  ON_BREAK <------------------------------+  (served BA customers)
//
// Only FREE counters can take a customer ("A counter cannot be assigned during its
// break", "A counter can only be assigned to one customer at a time").
//
// Data structure used: DoublyLinkedQueue<Customer*> (Ahmed, T2) for the line.
//   - enqueue / dequeue are O(1)        -> join the back, serve the front (FIFO)
//   - remove(Customer*)  is O(1) with the node pointer, O(n) by search
//     -> a customer that LEAVES or is ESCALATED from the middle of the line.
// The counter stores POINTERS only (SHARE, MOVE, DON'T COPY).
#ifndef COUNTER_H
#define COUNTER_H

#include <cstddef>
#include "CounterTypes.h"
#include "DoublyLinkedQueue.h"   // Ahmed T2

class Customer;                  // Khattab T6b -- only pointers are stored here

class Counter {
private:
    // ---- fixed data from the input file ----
    int         number;          // 1-based counter number (position in the file)
    CounterType type;            // Express / Standard
    int         openTime;        // OT
    int         breakAfter;      // BA : break after this many served customers (<=0 : never)
    int         breakDuration;   // BD

    // ---- changing data ----
    CounterState state;
    Customer*    current;        // customer in service (NULL unless BUSY)
    int          serviceEnd;     // finish time of the current service
    int          breakEnd;       // time at which the current break ends
    int          servedSinceBreak;  // customers SERVED since the last break

    DoublyLinkedQueue<Customer*> line;   // this counter's own queue of Regular customers

    Counter(const Counter&);             // a counter is never copied
    Counter& operator=(const Counter&);

public:
    Counter(int number, CounterType type, int openTime, int breakAfter, int breakDuration);

    // ---- fixed data ----
    int         getNumber() const        { return number; }
    CounterType getType() const          { return type; }
    int         getOpenTime() const      { return openTime; }
    int         getBreakAfter() const    { return breakAfter; }
    int         getBreakDuration() const { return breakDuration; }

    // ---- state queries ----
    CounterState getState() const        { return state; }
    bool isOpen() const                  { return state != NOT_OPEN; }
    bool isFree() const                  { return state == FREE; }
    bool isBusy() const                  { return state == BUSY; }
    bool isOnBreak() const               { return state == ON_BREAK; }
    Customer* getCurrentCustomer() const { return current; }
    int  getServiceEnd() const           { return serviceEnd; }
    int  getBreakEnd() const             { return breakEnd; }

    // ---- state transitions (T16). Each returns true only if it really changed state ----
    bool openIfDue(int t);                 // NOT_OPEN -> FREE   when t >= openTime
    bool endBreakIfDue(int t);             // ON_BREAK -> FREE   when t >= breakEnd
    bool beginService(Customer* c, int finishTime);   // FREE -> BUSY
    bool isServiceDue(int t) const;        // BUSY and t >= serviceEnd
    Customer* finishService(int t);        // BUSY -> FREE, or BUSY -> ON_BREAK if BA reached.
                                           // returns the customer that was served

    // ---- the counter's own queue (used by Khattab's joining / leave / escalation) ----
    DoublyLinkedQueue<Customer*>&       getLine()       { return line; }
    const DoublyLinkedQueue<Customer*>& getLine() const { return line; }

    // Load = customers waiting in the queue + (1 if busy or on a break)   [Checkout Criteria]
    // Used by the "join the counter with the smallest load" rule (T12).
    int getLoad() const;

    // One status line for Interactive mode (T21), e.g.
    //   "Counter 1 (Express): busy with customer 2 until t=13"
    // The queue itself is printed by the container's own print() (the UI calls it).
    void printStatus() const;
};

#endif
