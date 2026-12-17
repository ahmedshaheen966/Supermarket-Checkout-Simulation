// test_engine.cpp -- TEST MAIN (not part of the project; Shahin's main.cpp replaces it).
// One program, three ways to run the same simulation:
//   1) Engine test : prints the customer lines (compare with the .expected files)
//   2) Console UI  : Silent / Interactive mode (Esmail T21)
//   3) GUI         : CMU graphics window (Esmail B1) -- only if USE_GUI is defined in GuiConfig.h
#include "GuiConfig.h"
#include "LeakCheck.h"
#include "TestHarness.h"
#include "ConsoleUI.h"
#include "Cleanup.h"
#ifdef USE_GUI
#include "GuiUI.h"
#endif

static void printCustomerLines(TestWorld& w, const Simulator& sim)
{
    Customer* done[300]; int nd = 0;
    for (int i = 0; i < w.customers.size(); ++i) if (w.customers.at(i)->state == DONE) done[nd++] = w.customers.at(i);
    for (int i = 1; i < nd; ++i) { Customer* x = done[i]; int j = i - 1;
        while (j >= 0 && (done[j]->ft > x->ft || (done[j]->ft == x->ft && (done[j]->acceptedItems > x->acceptedItems ||
              (done[j]->acceptedItems == x->acceptedItems && done[j]->id > x->id))))) { done[j + 1] = done[j]; --j; }
        done[j + 1] = x; }
    for (int i = 0; i < nd; ++i) { Customer* c = done[i];
        std::cout << c->ft << " " << c->id << " " << c->checkIn << " " << c->wt << " " << c->st << " "
                  << c->acceptedItems << " " << c->total << " " << (c->undone ? "UNDONE" : "OK") << "\n"; }
    std::cout << "served=" << sim.getDoneCount() << " unserved=" << sim.getUnservedCount()
              << " autoEscalated=" << w.queues->autoEscalatedCount << " endTime=" << sim.getCurrentTime() << "\n";
}

int main(int argc, char** argv)
{
    enableLeakCheck();                                   // T24: Visual Studio reports leaks at exit

    int what = 1; std::string path;
    if (argc > 1) { path = argv[1]; if (argc > 2) what = argv[2][0] - '0'; }
    else {
        std::cout << "What do you want to run?\n  1) Engine test (customer lines)\n  2) Console UI (Silent / Interactive)\n"
                     "  3) GUI (needs USE_GUI + CMU library)\nChoice [1]: ";
        std::string line; std::getline(std::cin, line);
        if (!line.empty()) what = line[0] - '0';
        std::cout << "Input file [t1_sample.txt]: ";
        std::getline(std::cin, path);
        if (path.empty()) path = "t1_sample.txt";
    }

    TestWorld w;
    if (!w.load(path.c_str())) {
        std::cout << "Cannot open '" << path << "'. Put the .txt test files in the project folder or type the full path.\n";
        std::cout << "Press Enter to close..."; std::cin.get();
        return 1;
    }

    Simulator sim(w.cfg, *w.counters, w.events, *w.queues, w.inv, w.tm);

    if (what == 2) {
        ConsoleUI ui(sim, *w.counters, *w.queues, w.inv, w.tm);
        ui.askMode();
        while (!sim.isFinished()) { sim.step(); ui.afterStep(); }
        ui.onFinish();
    }
#ifdef USE_GUI
    else if (what == 3) {
        GuiUI ui(sim, *w.counters, *w.queues, w.inv, w.tm);
        while (!sim.isFinished()) { sim.step(); ui.afterStep(); }
        ui.onFinish();
    }
#endif
    else {
        sim.run();
        printCustomerLines(w, sim);
    }

    Cleanup::Report r = Cleanup::releaseAll(*w.counters, w.events, w.tm, w.customers, w.inv);   // T24
    Cleanup::print(r);
    if (argc <= 1) { std::cout << "Press Enter to close..."; std::cin.get(); }
    return 0;
}
