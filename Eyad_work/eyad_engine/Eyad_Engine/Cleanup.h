// Cleanup.h  --  Esmail T24 : "delete each object once"
//
// OWNERSHIP RULE (SHARE, MOVE, DON'T COPY): every object has exactly ONE owner, and only the
// owner deletes it. Every other structure only holds a pointer and, when destroyed, frees ITS
// OWN nodes but never the objects it points to.
//
//   object        allocated by     OWNER (the only one that deletes)      shared by (never delete)
//   ------------  ---------------  -------------------------------------  ---------------------------------
//   Counter       Loader           the counters Array<Counter*>           Simulator, CheckoutQueues, UI
//   Customer      Loader           CustomerRegistry                       counter queues, Express heap,
//                                                                         holding list, done list, Transactions
//   Product       Loader / Add     the catalogue (ID tree)                name tree, sort arrays, reports
//   Transaction   TransactionMgr   TransactionManager                     --
//   Event         Loader           EventList until dequeued, then the     --
//                                  Simulator deletes it after execute()
//
// Call Cleanup::releaseAll() ONCE, at the very end of main, after the output file is written.
//
// CONTRACT: every owner has   int destroyAll()   that deletes everything it owns, empties
// itself and returns how many objects it deleted (EventList, TransactionManager,
// CustomerRegistry, Inventory/catalogue).
#ifndef CLEANUP_H
#define CLEANUP_H

#include "Array.h"
#include "Counter.h"

class EventList;
class TransactionManager;
class CustomerRegistry;
class Inventory;

class Cleanup {
public:
    struct Report {
        int counters, customers, products, transactions, events;
        int total() const { return counters + customers + products + transactions + events; }
    };

    static Report releaseAll(Array<Counter*>& counters, EventList& events,
                             TransactionManager& transactions, CustomerRegistry& customers,
                             Inventory& inventory);

    // "Cleanup: deleted 3 counters, 5 customers, ..." (for the leak-check line at the end)
    static void print(const Report& r);
};

#endif
