// STAND-IN for Khattab T6b  Customer + CartLine
#ifndef CUSTOMER_H
#define CUSTOMER_H
enum CustomerType  { REGULAR_CUSTOMER, EXPRESS_CUSTOMER };
enum CustomerState { WAITING, IN_SERVICE, DONE, UNSERVED, LEFT };
struct CartLine { int pid; int requested; int accepted; int unitPrice; };
class Customer {
public:
    int id, checkIn, type, state, nLines, requestedItems;
    CartLine lines[20];
    int wt, st, ft, counterNo, acceptedItems, total; bool undone, autoEscalated;
    Customer(int id, int ct, int type) : id(id), checkIn(ct), type(type), state(WAITING), nLines(0),
        requestedItems(0), wt(0), st(0), ft(0), counterNo(0), acceptedItems(0), total(0), undone(false), autoEscalated(false) {}
    int getId() const { return id; }
    int getCheckInTime() const { return checkIn; }
    int getFinishTime() const { return ft; }
    int getNumItems() const { return requestedItems; }     // items in the cart (used by the UIs)
    void startService(int start, int counter, int accepted, int serviceTime) {
        wt = start - checkIn; st = serviceTime; ft = checkIn + wt + st;
        counterNo = counter; acceptedItems = accepted; state = IN_SERVICE; }
    void markDone() { state = DONE; }
    void markUnserved() { state = UNSERVED; }
};
#endif
