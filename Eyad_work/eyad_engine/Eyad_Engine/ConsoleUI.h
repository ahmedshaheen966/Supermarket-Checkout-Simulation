// ConsoleUI.h  --  Esmail T21
//
// Run mode chosen at startup (PDF, "Interactive Console Mode" -- mandatory in CP2):
//   SILENT      : nothing is printed (read input file, write output file).
//   INTERACTIVE : after every time step print a snapshot of the whole system and wait for Enter.
//
// Snapshot (layout of the PDF sample):
//   ======== Timestep 10 ========
//   Counter 1 (Express): busy with customer 2 until t=13   Queue: (empty)
//   Counter 2 (Standard): busy with customer 1 until t=15   Queue: [4]
//   Waiting Express: (none)
//   In-Service: [2 -> C1] [1 -> C2]
//   Done so far: 0   Unserved: 0   Transactions: 0
//   Low stock: 105 Juice (11)
//   -- press Enter to continue (r + Enter = run the rest without stopping) --
//
// The UI only reads. What it needs from the other modules (CONTRACT, read-only methods):
//   Counter            getNumber() getType() getState() getCurrentCustomer() printStatus()
//                      getLine().getCount()  getLine().itemAt(i)            (Eyad / Ahmed)
//   Customer           getId()                                            (Khattab)
//   CheckoutQueues     expressCount() holdingCount() getExpressInOrder(Customer**, int)   (Khattab)
//   Inventory          productCount() getAllProducts(Product**, int)      (Kareem)
//   Product            getId() getName() getStock()                       (Kareem)
//   TransactionManager getCount()                                         (Esmail)
//   Simulator          getCurrentTime() getDoneCount() getUnservedCount()  (Eyad)
#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include "SimulationView.h"
#include "Simulator.h"
#include "Array.h"
#include "Counter.h"

class CheckoutQueues;
class Inventory;
class TransactionManager;

class ConsoleUI : public SimulationView {
public:
    enum Mode { SILENT, INTERACTIVE };

private:
    const Simulator&    sim;
    Array<Counter*>&    counters;
    CheckoutQueues&     queues;
    Inventory&          inventory;
    TransactionManager& transactions;
    Mode mode;
    int  lowStockLimit;      // a product is "low" when its stock <= this (PDF sample: 11 is low, 13 is not)

    void printCounterLine(const Counter* c) const;
    void printQueueOf(const Counter* c) const;
    void printExpress() const;
    void printInService() const;
    void printLowStock() const;
    void waitForEnter();

    ConsoleUI(const ConsoleUI&);
    ConsoleUI& operator=(const ConsoleUI&);

public:
    ConsoleUI(const Simulator& sim, Array<Counter*>& counters, CheckoutQueues& queues,
              Inventory& inventory, TransactionManager& transactions, int lowStockLimit = 12);

    Mode askMode();                         // asks on the console, stores and returns the choice
    void setMode(Mode m)  { mode = m; }
    Mode getMode() const  { return mode; }

    void printSnapshot() const;             // the block shown above (always prints)

    // SimulationView
    void afterStep();                       // SILENT: nothing.  INTERACTIVE: snapshot + wait for Enter
    void onFinish();
};

#endif
