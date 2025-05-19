//
// Created by wsherman on 1/20/24.
//

#ifndef CIRSIM_SIM_COUNTER_H
#define CIRSIM_SIM_COUNTER_H

#include <gmpxx.h>

namespace cirsim {

class Simulation;

class SimCounter {
public:
    explicit SimCounter(Simulation &sim);

    virtual ~SimCounter();

    void CountTimeStep() const;

protected:
    Simulation &sim_;
};

} // namespace cirsim

#endif //CIRSIM_SIM_COUNTER_H
