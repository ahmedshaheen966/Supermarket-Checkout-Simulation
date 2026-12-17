// STAND-IN for Kareem T10/T15  catalogue + inventory
#ifndef INVENTORY_H
#define INVENTORY_H
#include <cstring>
#include "Customer.h"
class Product {
public:
    int pid; char name[24]; int price; int stock;
    Product(int pid, const char* nm, int price, int stock) : pid(pid), price(price), stock(stock) { std::strncpy(name, nm, 23); name[23] = 0; }
    int getId() const { return pid; }
    const char* getName() const { return name; }
    int getPrice() const { return price; }
    int getStock() const { return stock; }
};
class Inventory {
    Product* items[100]; int n; int rejectedUnits;
    Product* find(int pid) { for (int i = 0; i < n; ++i) if (items[i]->pid == pid) return items[i]; return 0; }
public:
    Inventory() : n(0), rejectedUnits(0) {}
    void add(int pid, const char* name, int price, int stock) { items[n++] = new Product(pid, name, price, stock); }
    void restock(int pid, int q) { Product* p = find(pid); if (p) p->stock += q; }
    void update(int pid, int price, int stock) { Product* p = find(pid); if (p) { p->price = price; p->stock = stock; } }
    int  stockOf(int pid) { Product* p = find(pid); return p ? p->stock : -1; }
    int  getRejectedUnits() const { return rejectedUnits; }
    // UI: number of products and a pointer array of them (POINTERS ONLY, catalogue untouched)
    int  productCount() const { return n; }
    int  getAllProducts(Product** out, int maxOut) const { int k = n < maxOut ? n : maxOut; for (int i = 0; i < k; ++i) out[i] = items[i]; return k; }
    // T24: the catalogue is the ONLY owner of Products
    int  destroyAll() { int k = n; for (int i = 0; i < n; ++i) delete items[i]; n = 0; return k; }
    // service start: partial fulfilment, price frozen now, rejected lines count as rejected units
    int checkout(Customer* c) {
        int accepted = 0, total = 0;
        for (int i = 0; i < c->nLines; ++i) {
            CartLine& l = c->lines[i]; Product* p = find(l.pid);
            if (!p) { l.accepted = 0; rejectedUnits += l.requested; continue; }
            int a = l.requested < p->stock ? l.requested : p->stock;
            p->stock -= a; l.accepted = a; l.unitPrice = p->price;
            rejectedUnits += l.requested - a; accepted += a; total += a * p->price;
        }
        c->total = total; return accepted;
    }
    void giveBack(Customer* c) { for (int i = 0; i < c->nLines; ++i) { Product* p = find(c->lines[i].pid); if (p) p->stock += c->lines[i].accepted; } }
};
#endif
