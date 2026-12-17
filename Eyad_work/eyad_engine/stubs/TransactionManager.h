// STAND-IN for Esmail T18  TransactionManager (+ Undo)
#ifndef TM_H
#define TM_H
#include "Inventory.h"
class TransactionManager {
    Inventory& inv; Customer* stack[100]; int top; int revenue; int created, undone;
public:
    TransactionManager(Inventory& i) : inv(i), top(0), revenue(0), created(0), undone(0) {}
    void record(Customer* c, int /*counterNo*/, int /*finishTime*/) { stack[top++] = c; revenue += c->total; ++created; }
    bool undoLast() { if (!top) return false; Customer* c = stack[--top]; inv.giveBack(c); revenue -= c->total; c->undone = true; ++undone; return true; }
    int getRevenue() const { return revenue; } int getCreated() const { return created; } int getUndone() const { return undone; }
};
#endif
