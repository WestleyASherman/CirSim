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

    // constants
    const mpf_class neg_one_;
    const mpf_class zero_;
    const mpf_class half_;
    const mpf_class one_;
};

} // namespace cirsim

#endif //CIRSIM_SIM_COUNTER_H
