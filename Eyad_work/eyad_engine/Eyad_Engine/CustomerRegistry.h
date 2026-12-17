// STAND-IN for Ahmed T5 / Khattab N3  registry  ID -> Customer*   (the ONLY owner of Customers)
#ifndef CUSTOMER_REGISTRY_H
#define CUSTOMER_REGISTRY_H
#include "Customer.h"
class CustomerRegistry {
    Customer* items[300]; int n;
public:
    CustomerRegistry() : n(0) {}
    void add(Customer* c) { items[n++] = c; }
    Customer* find(int id) { for (int i = 0; i < n; ++i) if (items[i]->id == id) return items[i]; return 0; }
    int size() const { return n; }
    Customer* at(int i) const { return items[i]; }
    int destroyAll() { int k = n; for (int i = 0; i < n; ++i) delete items[i]; n = 0; return k; }   // T24
};
#endif
