//
// Created by wsherman on 1/20/24.
//

#include "sim_counter.h"

#include "simulation.h"

namespace cirsim {

SimCounter::SimCounter(Simulation &sim)
        : sim_(sim) {
}

SimCounter::~SimCounter()
= default;

void SimCounter::CountTimeStep() const {
    for (BinGrid &bin_grid: sim_.bin_grids_) {
        bin_grid.CountTimeStep();
    }
}

} // namespace cirsim
