//
// Created by wsherman on 1/28/24.
//

#ifndef CIRSIM_LOCK_TIMER_H
#define CIRSIM_LOCK_TIMER_H

#include "lock_timer_cfg.h"
#include "entity.h"

namespace cirsim {

class SimCounter;

class LockTimer : public Entity {
public:
    explicit LockTimer(const LockTimerCfg& cfg, const std::size_t& iteration_ref);

    ~LockTimer() override;

    [[nodiscard]] bool IsCellLocked() const;

    [[nodiscard]] bool IsGridLocked() const;

    [[nodiscard]] bool IsGridLockIteration(long query_iteration) const;

protected:
    [[nodiscard]] bool IsIterationWithinSpans(const std::vector<TimeSpan>& spans) const;

    [[nodiscard]] bool IsSpanIteration(const std::vector<TimeSpan>& spans,
                                       long query_iteration) const;

    [[nodiscard]] bool IsAfterSpanStart(const std::vector<TimeSpan>& spans,
                                        std::size_t time_after) const;

    [[nodiscard]] bool IsBeforeSpanEnd(const std::vector<TimeSpan>& spans,
                                       std::size_t time_before) const;

    const LockTimerCfg& lock_timer_cfg_;
    // simulation iteration
    const std::size_t& iteration_ref_;
    // cycle iterations
    const std::size_t n_cycle_iterations_;
    // spans
    const std::vector<TimeSpan> cell_lock_spans_;
    const std::vector<TimeSpan> grid_lock_spans_;
};

} // namespace cirsim

#endif //CIRSIM_LOCK_TIMER_H
