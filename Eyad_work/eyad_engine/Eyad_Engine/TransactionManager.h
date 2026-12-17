// STAND-IN for Esmail T6d / T18  Transaction + TransactionManager (+ Undo)
#ifndef TM_H
#define TM_H
#include "Inventory.h"
class Transaction {
public:
    int number, customerId, counterNo, finishTime, total; Customer* customer;
    int getNumber() const { return number; }
    int getCustomerId() const { return customerId; }
    int getCounterNumber() const { return counterNo; }
    int getFinishTime() const { return finishTime; }
    int getBillTotal() const { return total; }
};
class TransactionManager {
    Inventory& inv; Transaction* stack[300]; int top; int revenue; int created, undone;
public:
    TransactionManager(Inventory& i) : inv(i), top(0), revenue(0), created(0), undone(0) {}
    void record(Customer* c, int counterNo, int finishTime) {
        Transaction* t = new Transaction; t->number = ++created; t->customerId = c->getId(); t->counterNo = counterNo;
        t->finishTime = finishTime; t->total = c->total; t->customer = c; stack[top++] = t; revenue += c->total; }
    bool undoLast() { if (!top) return false; Transaction* t = stack[--top]; inv.giveBack(t->customer); revenue -= t->total;
        t->customer->undone = true; ++undone; delete t; return true; }
    int getRevenue() const { return revenue; } int getCreated() const { return created; } int getUndone() const { return undone; }
    // UI: transactions still in the history (undone ones are removed)
    int getCount() const { return top; }
    int getRecent(Transaction** out, int maxOut) const { int k = top < maxOut ? top : maxOut; for (int i = 0; i < k; ++i) out[i] = stack[top - 1 - i]; return k; }
    // T24: the manager is the ONLY owner of Transactions
    int destroyAll() { int k = top; for (int i = 0; i < top; ++i) delete stack[i]; top = 0; return k; }
};
#endif
