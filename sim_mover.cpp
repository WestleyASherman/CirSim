//
// Created by wsherman on 1/20/24.
//

#include "sim_mover.h"

#include <iostream>

#include "simulation.h"
#include "col/col_none.h"

namespace cirsim {

SimMover::SimMover(Simulation &sim)
        : zero_("0.0"),
          sim_(sim),
          mov_finders_(CreateMovFinders(sim)),
          col_apply_env_(sim_.counter_) {
}

SimMover::~SimMover()
= default;

void SimMover::FindAndApplyNextCollision(mpf_class &step_time_remaining) const {
    std::unique_ptr<ColNext> col = std::make_unique<ColNone>(step_time_remaining);

    for (const std::unique_ptr<MovFinder> &mov_finder: mov_finders_) {
        mov_finder->NextCollision(col);
    }

    if (col->next_collision_time_ < step_time_remaining) {
        //std::cout << "collision <= remaining: "
        //        << next_collision_time << " "
        //                << time_remaining << std::endl;
        MovePositionsByTimeIncrement(col->next_collision_time_);
        step_time_remaining -= col->next_collision_time_;
    } else {
        MovePositionsByTimeIncrement(step_time_remaining);
        step_time_remaining = zero_;
    }

    col->Apply(col_apply_env_);
}

void SimMover::MovePositionsByTimeIncrement(const mpf_class &time_increment) const {
}

std::vector<std::unique_ptr<MovFinder>> SimMover::CreateMovFinders(Simulation &sim) {
    std::vector<std::unique_ptr<MovFinder>> mov_finders;
    mov_finders.reserve(1);

    return mov_finders;
}

} // namespace cirsim
