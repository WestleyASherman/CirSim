//
// Created by wsherman on 1/20/24.
//

#include "sim_counter.h"

#include "simulation.h"

namespace cirsim {

SimCounter::SimCounter(Simulation &sim)
        : sim_(sim),
        // constants
          neg_one_("-1.0"),
          zero_("0.0"),
          half_("0.5"),
          one_("1.0") {
}

SimCounter::~SimCounter()
= default;

void SimCounter::CountTimeStep() const {

}

} // namespace cirsim
