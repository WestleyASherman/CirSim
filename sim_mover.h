//
// Created by wsherman on 1/20/24.
//

#ifndef CIRSIM_SIM_MOVER_H
#define CIRSIM_SIM_MOVER_H

#include <gmpxx.h>

#include "col/col_apply_env.h"
#include "mov/mov_finder.h"

namespace cirsim {

class Simulation;

class SimMover {
public:
    explicit SimMover(Simulation &sim);

    virtual ~SimMover();

    void FindAndApplyNextCollision(mpf_class &step_time_remaining) const;

protected:
    void MovePositionsByTimeIncrement(const mpf_class &time_increment) const;

    static std::vector<std::unique_ptr<MovFinder>> CreateMovFinders(Simulation &sim);

    const mpf_class zero_;
    Simulation &sim_;
    const std::vector<std::unique_ptr<MovFinder>> mov_finders_;
    const ColApplyEnv col_apply_env_;
};

} // namespace cirsim

#endif //CIRSIM_SIM_MOVER_H
