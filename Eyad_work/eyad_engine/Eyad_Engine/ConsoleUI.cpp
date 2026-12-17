// ConsoleUI.cpp  --  Esmail T21
#include "ConsoleUI.h"
#include "Customer.h"
#include "CheckoutQueues.h"
#include "Inventory.h"
#include "TransactionManager.h"
#include <iostream>

ConsoleUI::ConsoleUI(const Simulator& sim, Array<Counter*>& counters, CheckoutQueues& queues,
                     Inventory& inventory, TransactionManager& transactions, int lowStockLimit)
    : sim(sim), counters(counters), queues(queues), inventory(inventory),
      transactions(transactions), mode(SILENT), lowStockLimit(lowStockLimit)
{
}

// ------------------------------------------------------------------ mode selection

ConsoleUI::Mode ConsoleUI::askMode()
{
    for (;;) {
        std::cout << "Select run mode:\n"
                  << "  1) Silent       (read the input file, write the output file)\n"
                  << "  2) Interactive  (snapshot after every time step, press Enter to continue)\n"
                  << "Choice [1/2]: ";
        int choice = 0;
        if (!(std::cin >> choice)) {            // end of input: keep the safe default
            std::cin.clear();
            mode = SILENT;
            return mode;
        }
        std::cin.ignore(10000, '\n');           // drop the rest of the line
        if (choice == 1) { mode = SILENT;      return mode; }
        if (choice == 2) { mode = INTERACTIVE; return mode; }
        std::cout << "Please type 1 or 2.\n";
    }
}

// ------------------------------------------------------------------ SimulationView

void ConsoleUI::afterStep()
{
    if (mode != INTERACTIVE)
        return;
    printSnapshot();
    waitForEnter();
}

void ConsoleUI::onFinish()
{
    if (mode != INTERACTIVE)
        return;
    std::cout << "======== Simulation finished at t=" << sim.getCurrentTime() << " ========\n"
              << "Served: " << sim.getDoneCount() << "   Unserved: " << sim.getUnservedCount()
              << "   Transactions: " << transactions.getCount() << "\n";
}

void ConsoleUI::waitForEnter()
{
    std::cout << "-- press Enter to continue (r + Enter = run the rest without stopping) --";
    std::cout.flush();
    char first = 0;
    std::cin.get(first);                        // first character of the line (or EOF)
    if (std::cin.eof()) { std::cin.clear(); std::cout << "\n"; return; }
    if (first == 'r' || first == 'R')
        mode = SILENT;                          // stop printing, finish the run quietly
    if (first != '\n')
        std::cin.ignore(10000, '\n');           // discard the rest of the line
}

// ------------------------------------------------------------------ the snapshot

void ConsoleUI::printSnapshot() const
{
    std::cout << "\n======== Timestep " << sim.getCurrentTime() << " ========\n";

    for (int i = 0; i < counters.size(); ++i) {
        printCounterLine(counters[i]);
        printQueueOf(counters[i]);
        std::cout << "\n";
    }

    if (queues.holdingCount() > 0)
        std::cout << "Holding (no counter open): " << queues.holdingCount() << " customer(s)\n";

    printExpress();
    printInService();
    std::cout << "Done so far: " << sim.getDoneCount()
              << "   Unserved: " << sim.getUnservedCount()
              << "   Transactions: " << transactions.getCount() << "\n";
    printLowStock();
}

void ConsoleUI::printCounterLine(const Counter* c) const
{
    c->printStatus();                           // "Counter 1 (Express): busy with customer 2 until t=13"
    std::cout << "   ";
}

// "Queue: [4] [7]"  or  "Queue: (empty)"  -- Regular customers, in service order
void ConsoleUI::printQueueOf(const Counter* c) const
{
    std::cout << "Queue: ";
    const int n = c->getLine().getCount();
    if (n == 0) { std::cout << "(empty)"; return; }
    for (int i = 0; i < n; ++i) {
        if (i > 0) std::cout << " ";
        std::cout << "[" << c->getLine().itemAt(i)->getId() << "]";
    }
}

// "Waiting Express: [6] [11]"  best customer first, or "(none)"
void ConsoleUI::printExpress() const
{
    std::cout << "Waiting Express: ";
    const int n = queues.expressCount();
    if (n == 0) { std::cout << "(none)\n"; return; }
    Customer** list = new Customer*[n];
    const int got = queues.getExpressInOrder(list, n);
    for (int i = 0; i < got; ++i) {
        if (i > 0) std::cout << " ";
        std::cout << "[" << list[i]->getId() << "]";
    }
    std::cout << "\n";
    delete[] list;                              // the array only; the customers are not ours
}

// "In-Service: [2 -> C1] [1 -> C2]"
void ConsoleUI::printInService() const
{
    std::cout << "In-Service: ";
    bool any = false;
    for (int i = 0; i < counters.size(); ++i) {
        const Counter* c = counters[i];
        if (!c->isBusy()) continue;
        std::cout << (any ? " " : "") << "[" << c->getCurrentCustomer()->getId()
                  << " -> C" << c->getNumber() << "]";
        any = true;
    }
    std::cout << (any ? "\n" : "(none)\n");
}

// products with stock <= lowStockLimit (zero stock included)
void ConsoleUI::printLowStock() const
{
    std::cout << "Low stock: ";
    const int n = inventory.productCount();
    Product** list = new Product*[n > 0 ? n : 1];
    const int got = inventory.getAllProducts(list, n);
    bool any = false;
    for (int i = 0; i < got; ++i) {
        if (list[i]->getStock() > lowStockLimit) continue;
        std::cout << (any ? ", " : "") << list[i]->getId() << " " << list[i]->getName()
                  << " (" << list[i]->getStock() << ")";
        any = true;
    }
    std::cout << (any ? "\n" : "(none)\n");
    delete[] list;
}
