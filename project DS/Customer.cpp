#include "Customer.h"

Customer::Customer(int id, CustomerType t, int ct)
    : id(id), originalType(t), type(t), checkInTime(ct), cart(4), totalItems(0),
      status(NOT_ARRIVED), counterNumber(0), waitTime(0), serviceTime(0), finishTime(0),
      acceptedItems(0), billTotal(0), rejectedUnits(0), autoEscalated(false), undone(false)
{
}

void Customer::addCartLine(int productId, int quantity)
{
    cart.add(CartLine(productId, quantity));
    totalItems += quantity;
}

bool Customer::servedBefore(Customer* const& a, Customer* const& b)
{
    int ka = a->getExpressKey(), kb = b->getExpressKey();
    if (ka != kb) return ka < kb;
    if (a->checkInTime != b->checkInTime) return a->checkInTime < b->checkInTime;
    return a->id < b->id;
}
