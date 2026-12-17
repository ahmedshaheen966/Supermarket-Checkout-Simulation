// STAND-IN for Khattab T12-T14, N4, N5  queues: join (min load), express PQ, leave, urgent, auto-escalation, holding list
#ifndef CQ_H
#define CQ_H
#include "Array.h"
#include "Config.h"
#include "Counter.h"
#include "Customer.h"
#include "PriorityQueue.h"
// stand-in express priority: earlier check-in first, then fewer items (the real equation is Khattab T13)
inline bool expressBefore(Customer* const& a, Customer* const& b) {
    if (a->checkIn != b->checkIn) return a->checkIn < b->checkIn;
    return a->requestedItems < b->requestedItems;
}
class CheckoutQueues {
    Array<Counter*>& counters; const Config& cfg;
    PriorityQueue<Customer*> express; DoublyLinkedQueue<Customer*> holding;
public:
    int autoEscalatedCount;
    CheckoutQueues(Array<Counter*>& c, const Config& cf) : counters(c), cfg(cf), express(expressBefore), autoEscalatedCount(0) {}
    int expressCount() const { return express.getCount(); }
    int holdingCount() const { return holding.getCount(); }
    bool nextExpress(Customer*& out) { return express.dequeue(out); }
    // UI: copies the waiting Express customers (POINTERS ONLY) into out[], best first. Returns how many.
    int getExpressInOrder(Customer** out, int maxOut) const {
        int n = express.getCount() < maxOut ? express.getCount() : maxOut;
        for (int i = 0; i < n; ++i) out[i] = express.itemAt(i);
        return n;
    }
    void joinRegular(Customer* c) {
        Counter* best = NULL;
        for (int i = 0; i < counters.size(); ++i) { Counter* k = counters[i]; if (!k->isOpen()) continue;
            if (!best || k->getLoad() < best->getLoad() ||
               (k->getLoad() == best->getLoad() && k->getType() == STANDARD_COUNTER && best->getType() == EXPRESS_COUNTER)) best = k; }
        if (best) best->getLine().enqueue(c); else holding.enqueue(c);
    }
    void join(Customer* c) { if (c->type == EXPRESS_CUSTOMER) express.enqueue(c); else joinRegular(c); }
    void releaseHolding() { Customer* c; while (holding.dequeue(c)) joinRegular(c); }
    bool detach(Customer* c) {
        if (express.remove(c) || holding.remove(c)) return true;
        for (int i = 0; i < counters.size(); ++i) if (counters[i]->getLine().remove(c)) return true;
        return false;
    }
    void leave(Customer* c) { if (c->state == WAITING && detach(c)) c->state = LEFT; }
    void urgent(Customer* c) { if (c->state == WAITING && c->type == REGULAR_CUSTOMER && detach(c)) { c->type = EXPRESS_CUSTOMER; express.enqueue(c); } }
    void autoEscalate(int t) {
        Customer* late[50]; int n = 0;
        for (int i = 0; i < counters.size(); ++i) { DoublyLinkedQueue<Customer*>& l = counters[i]->getLine();
            for (int j = 0; j < l.getCount(); ++j) { Customer* c = l.itemAt(j); if (t - c->checkIn > cfg.getAutoEscalateAfter()) late[n++] = c; } }
        for (int i = 0; i < n; ++i) { detach(late[i]); late[i]->type = EXPRESS_CUSTOMER; late[i]->autoEscalated = true; ++autoEscalatedCount; express.enqueue(late[i]); }
    }
};
#endif
