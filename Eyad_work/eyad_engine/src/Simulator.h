// Simulator.h  --  Eyad (Engine) -- T17 (5-step loop) + N6 (unserved-customer loop)
//
// The Simulator is the CONDUCTOR: it owns the clock and calls the other modules in
// the exact order the requirements demand. It contains no product, queue-ordering,
// undo or file logic of its own.
//
// At every time step t (order is mandatory, "Order of Operations at Each Time Step"):
//   1. finishServices()   Finish Time = t : create transaction, free counter, start break if BA reached
//   2. updateCounters()   end breaks whose end = t, open counters whose Open Time = t
//   3. runEvents()        execute ALL events with timestamp = t, in file order
//   4. autoEscalate       Regular customers waiting more than AutoE move to the Express queue
//   5. assignCounters()   Express customers first, then each counter's own queue (+ N6 loop)
//
// ---------------------------------------------------------------------------------
// CONTRACT: the methods this class calls on the OTHER members' classes.
// (These are the only things Eyad needs from them. Names can be changed, but then
//  change them here and in Simulator.cpp only.)
//
//   Array<Counter*>            (Ahmed N1)     size(), operator[](int)
//   EventList                  (Shahin T7/T8) isEmpty(), nextTimestamp(), Event* dequeue()
//   Event                      (Shahin T7)    virtual void execute()
//   CheckoutQueues             (Khattab T12-T14, N5)
//        int  expressCount()                   customers in the Express priority queue
//        int  holdingCount()                   customers waiting because no counter is open (N5)
//        bool nextExpress(Customer*& out)      removes + returns the best Express customer (T13)
//        void autoEscalate(int t)              step 4 (T14)
//        void releaseHolding()                 holding list -> lines, called once counters open
//   Inventory                  (Kareem T15)   int checkout(Customer*)
//        deducts stock NOW for each cart line (partial fulfillment), records the accepted
//        quantity / price used / bill total on the customer's cart, counts rejected units,
//        and RETURNS the total accepted items (0 = every line rejected).
//   TransactionManager         (Esmail T18)   void record(Customer*, int counterNumber, int finishTime)
//   Customer                   (Khattab T6b)
//        getId(), getCheckInTime(), getFinishTime()
//        void startService(int startTime, int counterNumber, int acceptedItems, int serviceTime)
//              -> WT = startTime - CT, ST = serviceTime, FT = CT + WT + ST, state = IN_SERVICE
//        void markDone()        state = DONE
//        void markUnserved()    state = UNSERVED
// ---------------------------------------------------------------------------------
#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "Config.h"
#include "Counter.h"
#include "Array.h"          // Ahmed N1

class Customer;
class EventList;
class CheckoutQueues;
class Inventory;
class TransactionManager;

class Simulator {
private:
    const Config&       config;
    Array<Counter*>&    counters;        // owned by main / cleanup (T24), only used here
    EventList&          events;
    CheckoutQueues&     queues;
    Inventory&          inventory;
    TransactionManager& transactions;

    int currentTime;       // the time step that was simulated last (-1 before the first step)
    int doneCount;         // customers whose service has finished
    int unservedCount;     // customers whose cart was completely rejected (N6)

    // ---- the five steps ----
    void finishServices();     // 1
    void updateCounters();     // 2
    void runEvents();          // 3
    // 4 is queues.autoEscalate(currentTime)
    void assignCounters();     // 5

    // ---- helpers of step 5 ----
    Counter* firstAvailable(CounterType type);        // lowest-numbered FREE counter of that type
    bool     tryStartService(Counter* c, Customer* cust);   // false => cart fully rejected (N6)

    // ---- helpers of the stop condition ----
    int  inServiceCount() const;
    bool hasWaiting() const;
    bool canMakeProgress() const;

    Simulator(const Simulator&);
    Simulator& operator=(const Simulator&);

public:
    Simulator(const Config& config, Array<Counter*>& counters, EventList& events,
              CheckoutQueues& queues, Inventory& inventory, TransactionManager& transactions);

    // Simulates exactly ONE time step (t = 0, 1, 2, ...). main (Shahin T25) calls this in a
    // loop, and Interactive mode (Esmail T21) prints a snapshot after every call.
    void step();

    // "The simulation ends when all events are executed and there is no waiting or
    //  in-service customer."  (also true if nobody can ever be served: no counters)
    bool isFinished() const;

    // Silent mode: step() until isFinished().
    void run();

    // ---- read-only information for the UI, Statistics and main ----
    int getCurrentTime() const   { return currentTime; }
    int getDoneCount() const     { return doneCount; }
    int getUnservedCount() const { return unservedCount; }
    int getInServiceCount() const{ return inServiceCount(); }
};

#endif
