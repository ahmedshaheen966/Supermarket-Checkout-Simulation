// TestHarness.h -- TEST ONLY (not part of the project). Builds the whole world from an input file
// using the stand-in classes, the way Shahin's Loader (T8) will do it for real.
#ifndef TEST_HARNESS_H
#define TEST_HARNESS_H
#include <fstream>
#include <iostream>
#include <string>
#include "Config.h"
#include "Counter.h"
#include "Simulator.h"
#include "Customer.h"
#include "CustomerRegistry.h"
#include "Inventory.h"
#include "TransactionManager.h"
#include "CheckoutQueues.h"
#include "EventList.h"

class TestWorld {
public:
    Config cfg;
    Array<Counter*>*    counters;
    Inventory           inv;
    TransactionManager  tm;
    CheckoutQueues*     queues;
    EventList           events;
    CustomerRegistry    customers;

    TestWorld() : counters(NULL), tm(inv), queues(NULL) {}
    ~TestWorld() { delete queues; delete counters; }     // the containers only; objects go to Cleanup
    bool load(const char* path);
};

class GenericEvent : public Event {
    TestWorld& w; char code; int a, b, c; char name[24]; Customer* cust;
public:
    GenericEvent(TestWorld& w, char code, int ts, int a, int b, int c, const char* nm, Customer* cu)
        : Event(ts), w(w), code(code), a(a), b(b), c(c), cust(cu)
    { std::strncpy(name, nm, 23); name[23] = 0; }
    void execute() {
        switch (code) {
            case 'C': w.queues->join(cust); break;
            case 'L': { Customer* x = w.customers.find(a); if (x) w.queues->leave(x); } break;
            case 'U': { Customer* x = w.customers.find(a); if (x) w.queues->urgent(x); } break;
            case 'A': w.inv.add(a, name, b, c); break;
            case 'R': w.inv.restock(a, b); break;
            case 'M': w.inv.update(a, b, c); break;
            case 'Z': w.tm.undoLast(); break;
            default: break;               // D, F, G, O are not needed by these tests
        }
    }
};

inline bool TestWorld::load(const char* path)
{
    std::ifstream in(path);
    if (!in.is_open()) return false;
    int n, pay, bag, pe, ps, autoE;
    in >> n >> pay >> bag >> pe >> ps;
    cfg.setCounterCount(n); cfg.setDurations(pay, bag, pe, ps);
    counters = new Array<Counter*>(n);
    for (int i = 0; i < n; ++i) { char t; int ot, ba, bd; in >> t >> ot >> ba >> bd;
        counters->add(new Counter(i + 1, t == 'E' ? EXPRESS_COUNTER : STANDARD_COUNTER, ot, ba, bd)); }
    in >> autoE; cfg.setAutoEscalateAfter(autoE);
    int p; in >> p;
    for (int i = 0; i < p; ++i) { int pid, price, stock; char name[40], cat[40]; in >> pid >> name >> cat >> price >> stock; inv.add(pid, name, price, stock); }
    queues = new CheckoutQueues(*counters, cfg);
    int m; in >> m;
    for (int i = 0; i < m; ++i) {
        char code; in >> code; int a = 0, b = 0, c = 0, ts = 0; Customer* cu = NULL; char nm[40] = "";
        if (code == 'C') { char ty; int id, k; in >> ty >> ts >> id >> k;
            cu = new Customer(id, ts, ty == 'E' ? EXPRESS_CUSTOMER : REGULAR_CUSTOMER);
            for (int j = 0; j < k; ++j) { in >> cu->lines[j].pid >> cu->lines[j].requested; cu->requestedItems += cu->lines[j].requested; }
            cu->nLines = k; customers.add(cu); a = id; }
        else if (code == 'L' || code == 'U') { in >> ts >> a; }
        else if (code == 'A') { char ct[40]; in >> ts >> a >> nm >> ct >> b >> c; }
        else if (code == 'D' || code == 'F') { in >> ts >> a; }
        else if (code == 'G') { in >> ts >> nm; }
        else if (code == 'M') { in >> ts >> a >> b >> c; }
        else if (code == 'R') { in >> ts >> a >> b; }
        else if (code == 'O') { char k, o; in >> ts >> k >> o; }
        else { in >> ts; }                                    // Z
        events.add(new GenericEvent(*this, code, ts, a, b, c, nm, cu));
    }
    return true;
}
#endif
