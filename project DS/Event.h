#ifndef EVENT_H
#define EVENT_H

#include "Product.h"
#include "Customer.h"

// One line of the events section of the input file.
//   C check-in  L leave  U urgent  A add  D delete  M update  R restock
//   F find by ID  G find by name  O sort report  Z undo
// A single class is used because all events share the same life cycle
// (loaded -> queued by time -> executed once); only the relevant fields are filled.
class Event
{
private:
    char type;
    int timestamp;
    int customerId;                 // L, U (and C: same as customer->getId())
    Customer* customer;             // C only (allocated by the loader, shared afterwards)
    int productId;                  // A, D, M, R, F
    char name[Product::NAME_LEN];   // A, G
    char category[Product::NAME_LEN]; // A
    int price;                      // A, M
    int stock;                      // A, M
    int quantity;                   // R
    char sortKey;                   // O : 'P' price, 'S' stock
    char sortOrder;                 // O : 'A' ascending, 'D' descending

public:
    Event(char type, int timestamp);

    char getType() const { return type; }
    int getTimestamp() const { return timestamp; }
    int getCustomerId() const { return customerId; }
    Customer* getCustomer() const { return customer; }
    int getProductId() const { return productId; }
    const char* getName() const { return name; }
    const char* getCategory() const { return category; }
    int getPrice() const { return price; }
    int getStock() const { return stock; }
    int getQuantity() const { return quantity; }
    char getSortKey() const { return sortKey; }
    char getSortOrder() const { return sortOrder; }

    void setCustomerId(int v) { customerId = v; }
    void setCustomer(Customer* c) { customer = c; customerId = c->getId(); }
    void setProductId(int v) { productId = v; }
    void setName(const char* n);
    void setCategory(const char* c);
    void setPrice(int v) { price = v; }
    void setStock(int v) { stock = v; }
    void setQuantity(int v) { quantity = v; }
    void setSort(char key, char order) { sortKey = key; sortOrder = order; }
};

#endif
