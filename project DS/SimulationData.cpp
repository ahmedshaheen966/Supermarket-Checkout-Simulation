#include "SimulationData.h"

SimulationData::SimulationData()
    : expressQueue(Customer::servedBefore), nextTransactionNumber(1)
{
}

SimulationData::~SimulationData()
{
    // Counters
    for (int i = 0; i < counterList.size(); i++)
        delete counterList[i];

    // Events that were never executed (the customer they point to is owned by the registry)
    Event* e = nullptr;
    while (eventQueue.dequeue(e))
        delete e;

    // Transactions still on the history stack
    Transaction* t = nullptr;
    while (history.pop(t))
        delete t;

    // Customers: the registry owns every one of them exactly once
    customerRegistry.inOrder([](const int&, Customer* const& c) { delete c; });
    // The catalogue deletes its own products in its destructor.
}

bool SimulationData::registerCustomer(Customer* c)
{
    return customerRegistry.insert(c->getId(), c);
}

Customer* SimulationData::findCustomer(int id) const
{
    Customer* c = nullptr;
    return customerRegistry.find(id, c) ? c : nullptr;
}
