// Test driver for Eyad's engine. Reads the input file format of the spec, runs the Simulator
// and prints the customer lines (FT ID CT WT ST ITEMS TOTAL STATUS) sorted by FT, items, ID.
// Uses the stand-in classes in ../stubs. Not part of the project.
#include <fstream>
#include <iostream>
#include <string>
#include "Config.h"
#include "Counter.h"
#include "Simulator.h"
#include "Customer.h"
#include "Inventory.h"
#include "TransactionManager.h"
#include "CheckoutQueues.h"
#include "EventList.h"

struct World { Inventory* inv; CheckoutQueues* q; TransactionManager* tm; Customer* byId[100]; };

class GenericEvent : public Event {
    World& w; char code; int a, b, c; Customer* cust;
public:
    GenericEvent(World& w, char code, int ts, int a, int b, int c, Customer* cu) : Event(ts), w(w), code(code), a(a), b(b), c(c), cust(cu) {}
    void execute() {
        switch (code) {
        case 'C': w.q->join(cust); break;
        case 'L': if (w.byId[a]) w.q->leave(w.byId[a]); break;
        case 'U': if (w.byId[a]) w.q->urgent(w.byId[a]); break;
        case 'A': w.inv->add(a, b, c); break;
        case 'R': w.inv->restock(a, b); break;
        case 'M': w.inv->update(a, b, c); break;
        case 'Z': w.tm->undoLast(); break;
        default: break;               // D, F, G, O are not needed by these tests
        }
    }
};

int main(int argc, char** argv) 
{
    // File name: from the command line if given, otherwise ask (Enter = t1_sample.txt).
    // The file is looked for in the program's working directory (the project folder in Visual Studio).
    std::string path = "t1_sample.txt";
    if (argc > 1) path = argv[1];
    else {
        std::cout << "Input file [t1_sample.txt]: ";
        std::string line; std::getline(std::cin, line);
        if (!line.empty()) path = line;
    }
    std::ifstream in(path.c_str());
    if (!in.is_open()) {
        std::cout << "Cannot open '" << path << "'. Put the .txt test files in the project folder "
            "(the folder that contains the .vcxproj) or type the full path.\n";
        std::cout << "Press Enter to close..."; std::cin.get();
        return 1;
    }
    Config cfg; int n, pay, bag, pe, ps, autoE;
    in >> n >> pay >> bag >> pe >> ps;
    cfg.setCounterCount(n); cfg.setDurations(pay, bag, pe, ps);
    Array<Counter*> counters(n);
    for (int i = 0; i < n; ++i) {
        char t; int ot, ba, bd; in >> t >> ot >> ba >> bd;
        counters.add(new Counter(i + 1, t == 'E' ? EXPRESS_COUNTER : STANDARD_COUNTER, ot, ba, bd));
    }
    in >> autoE; cfg.setAutoEscalateAfter(autoE);
    Inventory inv; int p; in >> p;
    for (int i = 0; i < p; ++i) { int pid, price, stock; char name[40], cat[40]; in >> pid >> name >> cat >> price >> stock; inv.add(pid, price, stock); }
    CheckoutQueues queues(counters, cfg); TransactionManager tm(inv); EventList events;
    World w; w.inv = &inv; w.q = &queues; w.tm = &tm; for (int i = 0; i < 100; ++i) w.byId[i] = NULL;
    Customer* all[100]; int nAll = 0;
    int m; in >> m;
    for (int i = 0; i < m; ++i) {
        char code; in >> code; int a = 0, b = 0, c = 0, ts; Customer* cu = NULL;
        if (code == 'C') {
            char ty; int id, k; in >> ty >> ts >> id >> k;
            cu = new Customer(id, ts, ty == 'E' ? EXPRESS_CUSTOMER : REGULAR_CUSTOMER);
            for (int j = 0; j < k; ++j) { in >> cu->lines[j].pid >> cu->lines[j].requested; cu->requestedItems += cu->lines[j].requested; }
            cu->nLines = k; w.byId[id] = cu; all[nAll++] = cu; a = id;
        }
        else if (code == 'L' || code == 'U') { in >> ts >> a; }
        else if (code == 'A') { char nm[40], ct[40]; in >> ts >> a >> nm >> ct >> b >> c; }
        else if (code == 'D' || code == 'F') { in >> ts >> a; }
        else if (code == 'G') { char nm[40]; in >> ts >> nm; }
        else if (code == 'M') { in >> ts >> a >> b >> c; }
        else if (code == 'R') { in >> ts >> a >> b; }
        else if (code == 'O') { char k, o; in >> ts >> k >> o; }
        else { in >> ts; }                                    // Z
        events.add(new GenericEvent(w, code, ts, a, b, c, cu));
    }

    Simulator sim(cfg, counters, events, queues, inv, tm);
    sim.run();                                                // <-- Eyad's code

    // print served customers sorted by FT, then items, then ID
    Customer* done[100]; int nd = 0;
    for (int i = 0; i < nAll; ++i) if (all[i]->state == DONE) done[nd++] = all[i];
    for (int i = 1; i < nd; ++i) {
        Customer* x = done[i]; int j = i - 1;
        while (j >= 0 && (done[j]->ft > x->ft || (done[j]->ft == x->ft && (done[j]->acceptedItems > x->acceptedItems ||
            (done[j]->acceptedItems == x->acceptedItems && done[j]->id > x->id))))) {
            done[j + 1] = done[j]; --j;
        }
        done[j + 1] = x;
    }
    for (int i = 0; i < nd; ++i) {
        Customer* c = done[i];
        std::cout << c->ft << " " << c->id << " " << c->checkIn << " " << c->wt << " " << c->st << " "
            << c->acceptedItems << " " << c->total << " " << (c->undone ? "UNDONE" : "OK") << "\n";
    }
    std::cout << "served=" << sim.getDoneCount() << " unserved=" << sim.getUnservedCount()
        << " autoEscalated=" << queues.autoEscalatedCount << " endTime=" << sim.getCurrentTime() << "\n";

    for (int i = 0; i < nAll; ++i) delete all[i];
    for (int i = 0; i < counters.size(); ++i) delete counters[i];
    std::cout << "Press Enter to close..."; std::cin.get();
    return 0;
}
