//
// Created by wsherman on 1/28/24.
//

#include "lock_timer.h"

namespace cirsim {

LockTimer::LockTimer(const LockTimerCfg &cfg, const std::size_t &iteration_ref)
        : Entity(cfg),
          lock_timer_cfg_(cfg),
          iteration_ref_(iteration_ref),
          n_cycle_iterations_(cfg.n_cycle_iterations_),
          cell_lock_spans_(cfg.cell_lock_spans_),
          grid_lock_spans_(cfg.grid_lock_spans_) {
}

LockTimer::~LockTimer()
= default;

bool LockTimer::IsCellLocked() const {
    return IsIterationWithinSpans(cell_lock_spans_);
}

bool LockTimer::IsGridLocked() const {
    return IsIterationWithinSpans(grid_lock_spans_);
}

bool LockTimer::IsIterationWithinSpans(const std::vector<TimeSpan> &spans) const {
    const std::size_t cycle_iteration = iteration_ref_ % n_cycle_iterations_;
    auto predicate = [&cycle_iteration](const TimeSpan &span) -> bool {
        return span.Contains(cycle_iteration);
    };
    return std::any_of(spans.begin(), spans.end(), predicate);
}

} // namespace cirsim
