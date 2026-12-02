#ifndef SIMULATION_DATA_H
#define SIMULATION_DATA_H

#include "DynamicArray.h"
#include "LinkedQueue.h"
#include "Stack.h"
#include "PriorityQueue.h"
#include "BinarySearchTree.h"
#include "Catalogue.h"
#include "Counter.h"
#include "Customer.h"
#include "Event.h"
#include "Transaction.h"
#include "SimConfig.h"
#include "Statistics.h"

// Holds EVERY list used by the simulation. It is pure storage (no simulation logic and no
// file I/O), so the loader, the simulator (checkpoint 2) and any display can all use it
// without knowing about each other.
//
//  list                       data structure                      why
//  counters                   DynamicArray<Counter*>              fixed N, index = number-1
//  catalogue                  BinarySearchTree<int, Customer*>         BST(ID) + BST(name)
//  events                     LinkedQueue<Event*>                 sorted by time, consumed in order
//  Express waiting customers  PriorityQueue<Customer*> (heap)     next customer in O(1)
//  Regular waiting customers  LinkedQueue<Customer*> per Counter  FIFO, remove from the middle
//  transaction history        Stack<Transaction*>                 Undo = most recent = top
//  customer registry          AVLTree<int, Customer*>             find by ID for L / U; owns customers
//  done / left / unserved     DynamicArray<Customer*>             append only, sorted once at the end
class SimulationData
{
private:
    SimConfig config;
    Statistics stats;
    Catalogue catalogue;
    DynamicArray<Counter*> counterList;
    LinkedQueue<Event*> eventQueue;
    PriorityQueue<Customer*> expressQueue;
    Stack<Transaction*> history;
    BinarySearchTree<int, Customer*> customerRegistry;
    DynamicArray<Customer*> doneCustomers;
    DynamicArray<Customer*> leftCustomers;
    DynamicArray<Customer*> unservedCustomers;
    int nextTransactionNumber;

public:
    SimulationData();
    ~SimulationData();

    SimulationData(const SimulationData&) = delete;
    SimulationData& operator=(const SimulationData&) = delete;

    SimConfig& getConfig() { return config; }
    Statistics& getStats() { return stats; }
    Catalogue& getCatalogue() { return catalogue; }
    DynamicArray<Counter*>& getCounters() { return counterList; }
    LinkedQueue<Event*>& getEvents() { return eventQueue; }
    PriorityQueue<Customer*>& getExpressQueue() { return expressQueue; }
    Stack<Transaction*>& getHistory() { return history; }
    BinarySearchTree<int, Customer*>& getCustomerRegistry() { return customerRegistry; }
    DynamicArray<Customer*>& getDoneCustomers() { return doneCustomers; }
    DynamicArray<Customer*>& getLeftCustomers() { return leftCustomers; }
    DynamicArray<Customer*>& getUnservedCustomers() { return unservedCustomers; }

    int takeNextTransactionNumber() { return nextTransactionNumber++; }

    // Registers a customer (takes ownership). False if the ID is already used.
    bool registerCustomer(Customer* c);
    Customer* findCustomer(int id) const;
};

#endif
