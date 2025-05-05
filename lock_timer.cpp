//
// Created by wsherman on 1/28/24.
//

#include <functional>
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

bool LockTimer::IsGridLockIteration(long query_iteration) const {
    return IsSpanIteration(grid_lock_spans_, query_iteration);
}

bool LockTimer::IsIterationWithinSpans(const std::vector<TimeSpan> &spans) const {
    const std::size_t cycle_iteration = iteration_ref_ % n_cycle_iterations_;
    auto predicate = [&cycle_iteration](const TimeSpan &span) -> bool {
        return span.Contains(cycle_iteration);
    };
    return std::any_of(spans.begin(), spans.end(), predicate);
}


bool LockTimer::IsSpanIteration(const std::vector<TimeSpan> &spans,
                                long query_iteration) const {
    return query_iteration >= 0
           ? IsAfterSpanStart(spans, query_iteration)
           : IsBeforeSpanEnd(spans, (std::size_t) (-query_iteration - 1L));

}

bool LockTimer::IsAfterSpanStart(const std::vector<TimeSpan> &spans,
                                 std::size_t time_after) const {
    const std::size_t cycle_iteration = iteration_ref_ % n_cycle_iterations_;
    auto predicate =
            [&cycle_iteration, &time_after](const TimeSpan &span) -> bool {
                return span.IsAfterSpanStart(cycle_iteration, time_after);
            };
    return std::any_of(spans.begin(), spans.end(), predicate);
}

bool LockTimer::IsBeforeSpanEnd(const std::vector<TimeSpan> &spans,
                                std::size_t time_before) const {
    const std::size_t cycle_iteration = iteration_ref_ % n_cycle_iterations_;
    auto predicate =
            [&cycle_iteration, &time_before](const TimeSpan &span) -> bool {
                return span.IsBeforeSpanEnd(cycle_iteration, time_before);
            };
    return std::any_of(spans.begin(), spans.end(), predicate);
}

} // namespace cirsim
