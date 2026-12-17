// Cleanup.cpp  --  Esmail T24
#include "Cleanup.h"
#include "EventList.h"
#include "TransactionManager.h"
#include "CustomerRegistry.h"
#include "Inventory.h"
#include <iostream>

Cleanup::Report Cleanup::releaseAll(Array<Counter*>& counters, EventList& events,
                                    TransactionManager& transactions, CustomerRegistry& customers,
                                    Inventory& inventory)
{
    Report r;
    r.events       = events.destroyAll();          // events that never ran (normally 0)
    r.transactions = transactions.destroyAll();    // they only point to customers
    r.customers    = customers.destroyAll();       // the registry owns every Customer once
    r.products     = inventory.destroyAll();       // the catalogue owns every Product once

    r.counters = 0;                                // counters are deleted LAST: their queues
    for (int i = 0; i < counters.size(); ++i) {    // only free their own nodes (no customer access)
        if (counters[i] != NULL) {
            delete counters[i];
            counters[i] = NULL;                    // a second call can not delete it again
            ++r.counters;
        }
    }
    return r;
}

void Cleanup::print(const Report& r)
{
    std::cerr << "Cleanup: deleted " << r.counters << " counters, " << r.customers << " customers, "
              << r.products << " products, " << r.transactions << " transactions, "
              << r.events << " events (" << r.total() << " objects)\n";
}
