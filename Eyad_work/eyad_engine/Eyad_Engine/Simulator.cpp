// Simulator.cpp  --  Eyad (Engine) -- T17 + N6
#include <cstddef>
#include "Simulator.h"
#include "Customer.h"            // Khattab
#include "Event.h"               // Shahin
#include "EventList.h"           // Shahin
#include "CheckoutQueues.h"      // Khattab
#include "Inventory.h"           // Kareem
#include "TransactionManager.h"  // Esmail

Simulator::Simulator(const Config& config, Array<Counter*>& counters, EventList& events,
                     CheckoutQueues& queues, Inventory& inventory,
                     TransactionManager& transactions)
    : config(config), counters(counters), events(events), queues(queues),
      inventory(inventory), transactions(transactions),
      currentTime(-1), doneCount(0), unservedCount(0)
{
}

// =====================================================================  main loop

void Simulator::step()
{
    ++currentTime;                         // discrete time steps of 1 unit, starting at t = 0

    finishServices();                      // 1
    updateCounters();                      // 2
    runEvents();                           // 3
    queues.autoEscalate(currentTime);      // 4  (Khattab T14: waiting time > AutoE -> Express queue)
    assignCounters();                      // 5
}

void Simulator::run()
{
    while (!isFinished())
        step();
}

bool Simulator::isFinished() const
{
    bool nothingLeftToDo = events.isEmpty() && !hasWaiting() && inServiceCount() == 0;
    // Safety net: customers are still waiting but no counter can ever work again
    // (e.g. N = 0). Without this the loop would never stop.
    bool stuck = hasWaiting() && !canMakeProgress();
    return nothingLeftToDo || stuck;
}

// =====================================================================  step 1

// "Finish the services whose Finish Time = t: create their transactions and free their
//  counters. Start the break of a counter that has reached its Break After."
// Counters are visited in number order, so if two services finish at the same t the
// transaction of the lower counter number is created first.
void Simulator::finishServices()
{
    for (int i = 0; i < counters.size(); ++i) {
        Counter* c = counters[i];
        if (!c->isServiceDue(currentTime))
            continue;

        Customer* done = c->finishService(currentTime);   // BUSY -> FREE or ON_BREAK
        done->markDone();
        transactions.record(done, c->getNumber(), done->getFinishTime());
        ++doneCount;
    }
}

// =====================================================================  step 2

// "End the breaks whose end time = t, and open the counters whose Open Time = t."
void Simulator::updateCounters()
{
    bool someCounterOpened = false;

    for (int i = 0; i < counters.size(); ++i) {
        Counter* c = counters[i];
        c->endBreakIfDue(currentTime);
        if (c->openIfDue(currentTime))
            someCounterOpened = true;
    }

    // N5 (Khattab): customers who checked in while NO counter was open now join a line.
    if (someCounterOpened && queues.holdingCount() > 0)
        queues.releaseHolding();
}

// =====================================================================  step 3

// "Execute ALL events whose timestamp = t, in the order they appear in the input file."
// The events are already sorted by time, so we just take them from the front.
// (<= instead of == so an event can never be skipped and block the end of the simulation.)
// Ownership: dequeue() MOVES the event out of the list, so it is deleted here, once.
void Simulator::runEvents()
{
    while (!events.isEmpty() && events.nextTimestamp() <= currentTime) {
        Event* e = events.dequeue();
        e->execute();
        delete e;
    }
}

// =====================================================================  step 5  (+ N6)

Counter* Simulator::firstAvailable(CounterType type)
{
    for (int i = 0; i < counters.size(); ++i) {
        Counter* c = counters[i];
        if (c->getType() == type && c->isFree())
            return c;
    }
    return NULL;
}

// Tries to put 'cust' on counter 'c' RIGHT NOW (service start).
//   - stock is checked and deducted now, price is frozen now  (Inventory rules 2, 3, 6)
//   - returns false if EVERY line was rejected  (rule 5): no counter is occupied, no
//     transaction is created and the visit does not count towards Break After.
bool Simulator::tryStartService(Counter* c, Customer* cust)
{
    int accepted = inventory.checkout(cust);

    if (accepted == 0) {                   // customer leaves without buying anything
        cust->markUnserved();
        ++unservedCount;
        return false;
    }

    int serviceTime = config.serviceTime(c->getType(), accepted);   // PAY + BAG + items * per-item
    cust->startService(currentTime, c->getNumber(), accepted, serviceTime);
    c->beginService(cust, currentTime + serviceTime);               // FREE -> BUSY
    return true;
}

// "Assign the available counters to customers (starting with the Express customers),
//  deducting the stock of each assigned customer."
void Simulator::assignCounters()
{
    // ---- Phase A : Express customers first --------------------------------------
    // Any available counter may serve them, but Express counters are used BEFORE
    // Standard ones. If a cart is fully rejected the counter stays FREE, so the next
    // loop turn gives it the NEXT Express customer in the same time step (N6).
    while (queues.expressCount() > 0) {
        Counter* c = firstAvailable(EXPRESS_COUNTER);
        if (c == NULL)
            c = firstAvailable(STANDARD_COUNTER);
        if (c == NULL)
            break;                         // everybody is busy: they wait for the next time step

        Customer* x = NULL;
        queues.nextExpress(x);             // best Express customer (priority equation, T13)
        tryStartService(c, x);
    }

    // ---- Phase B : Regular customers --------------------------------------------
    // Every counter that is STILL available serves the front of ITS OWN queue (FIFO).
    // Express counters are visited before Standard ones (same rule as Phase A and as the
    // team report, section 1.4 step 5), so when two counters compete for the last unit of
    // a product at the same time step the order is deterministic.
    //
    // N6 -- the unserved-customer loop:
    //   "If all lines are rejected, the counter takes the next customer in the same
    //    time step". tryStartService() returns false and the counter is still FREE,
    //    so the while-loop simply pulls the next customer of the queue.
    //    It stops when a customer is really served (counter BUSY) or the queue is empty.
    for (int pass = 0; pass < 2; ++pass) {
        CounterType wanted = (pass == 0) ? EXPRESS_COUNTER : STANDARD_COUNTER;
        for (int i = 0; i < counters.size(); ++i) {
            Counter* c = counters[i];
            if (c->getType() != wanted)
                continue;
            while (c->isFree()) {
                Customer* next = NULL;
                if (!c->getLine().dequeue(next))
                    break;                 // empty queue: the counter stays free
                tryStartService(c, next);
            }
        }
    }
}

// =====================================================================  stop condition

int Simulator::inServiceCount() const
{
    int n = 0;
    for (int i = 0; i < counters.size(); ++i)
        if (counters[i]->isBusy())
            ++n;
    return n;
}

// Anybody waiting: in the Express queue, in the holding list, or in a counter's line.
bool Simulator::hasWaiting() const
{
    if (queues.expressCount() > 0 || queues.holdingCount() > 0)
        return true;
    for (int i = 0; i < counters.size(); ++i)
        if (!counters[i]->getLine().isEmpty())
            return true;
    return false;
}

// True if some counter is not open yet, busy or on break (it will free up later) or
// there are still events to run.
bool Simulator::canMakeProgress() const
{
    if (!events.isEmpty())
        return true;
    for (int i = 0; i < counters.size(); ++i)
        if (counters[i]->getState() != FREE)
            return true;
    return false;
}
