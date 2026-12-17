// SimulationView.h  --  Esmail T21 / B1
// What main (Shahin T25) needs from ANY user interface, so main never cares which one is used:
//
//     while (!sim.isFinished()) { sim.step(); view->afterStep(); }
//     (write the output file)
//     view->onFinish();
//
// ConsoleUI (Silent / Interactive) and GuiUI both implement it. The UIs only READ the
// simulation: they never change a counter, a queue, the stock or a transaction.
#ifndef SIMULATION_VIEW_H
#define SIMULATION_VIEW_H

class SimulationView {
public:
    virtual ~SimulationView() {}
    virtual void afterStep() = 0;   // called after EVERY time step
    virtual void onFinish() = 0;    // called once, when the simulation is over
};

#endif
