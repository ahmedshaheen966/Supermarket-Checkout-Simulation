#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "DynamicArray.h"

enum CustomerType { CUST_REGULAR, CUST_EXPRESS };
enum CustomerStatus { NOT_ARRIVED, WAITING, IN_SERVICE, DONE, LEFT, UNSERVED };

// One cart line: (product ID, requested quantity).
struct CartLine
{
    int productId;
    int quantity;
    CartLine() : productId(0), quantity(0) {}
    CartLine(int p, int q) : productId(p), quantity(q) {}
};

// Allocated ONCE when the input file is loaded; every list afterwards only points to it.
class Customer
{
private:
    int id;
    CustomerType originalType;      // type at check-in (used by the statistics)
    CustomerType type;              // current type (changes on escalation)
    int checkInTime;                // CT
    DynamicArray<CartLine> cart;
    int totalItems;                 // sum of requested quantities
    CustomerStatus status;

    // Filled in during the simulation (checkpoint 2)
    int counterNumber;              // counter that served / queued the customer (0 = none)
    int waitTime;                   // WT
    int serviceTime;                // ST
    int finishTime;                 // FT
    int acceptedItems;
    int billTotal;
    int rejectedUnits;
    bool autoEscalated;
    bool undone;

public:
    // Weight of the item count in the Express priority equation (see docs).
    static const int ITEM_WEIGHT = 2;

    Customer(int id, CustomerType type, int checkInTime);

    void addCartLine(int productId, int quantity);

    int getId() const { return id; }
    CustomerType getType() const { return type; }
    CustomerType getOriginalType() const { return originalType; }
    int getCheckInTime() const { return checkInTime; }
    int getTotalItems() const { return totalItems; }
    CustomerStatus getStatus() const { return status; }
    int getCartSize() const { return cart.size(); }
    const CartLine& getCartLine(int i) const { return cart[i]; }

    int getCounterNumber() const { return counterNumber; }
    int getWaitTime() const { return waitTime; }
    int getServiceTime() const { return serviceTime; }
    int getFinishTime() const { return finishTime; }
    int getAcceptedItems() const { return acceptedItems; }
    int getBillTotal() const { return billTotal; }
    int getRejectedUnits() const { return rejectedUnits; }
    bool isAutoEscalated() const { return autoEscalated; }
    bool isUndone() const { return undone; }

    void setType(CustomerType t) { type = t; }
    void setStatus(CustomerStatus s) { status = s; }
    void setCounterNumber(int c) { counterNumber = c; }
    void setWaitTime(int w) { waitTime = w; }
    void setServiceTime(int s) { serviceTime = s; }
    void setFinishTime(int f) { finishTime = f; }
    void setAcceptedItems(int a) { acceptedItems = a; }
    void setBillTotal(int b) { billTotal = b; }
    void setRejectedUnits(int r) { rejectedUnits = r; }
    void setAutoEscalated(bool v) { autoEscalated = v; }
    void setUndone(bool v) { undone = v; }

    // Express priority key: smaller = served first.
    //   key = CheckIn + ITEM_WEIGHT * Items
    // Escalated customers keep their ORIGINAL CT and item count.
    int getExpressKey() const { return checkInTime + ITEM_WEIGHT * totalItems; }

    // Comparator for the Express priority queue (ties: earlier CT, then smaller ID).
    static bool servedBefore(Customer* const& a, Customer* const& b);
};

#endif
