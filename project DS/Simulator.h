#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "SimulationData.h"

// Runs the time-step simulation (logic is added in Checkpoint 2).
// It only talks to the data through SimulationData, never to files or the console.
class Simulator
{
private:
    SimulationData& data;       // shared storage, not owned
    int currentTime;            // current timestep

public:
    explicit Simulator(SimulationData& d) : data(d), currentTime(0) {}

    int getCurrentTime() const { return currentTime; }
    // run(), step(), and the five per-step phases are added in Checkpoint 2
};

#endif
