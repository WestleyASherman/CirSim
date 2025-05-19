//
// Created by wsherman on 1/27/24.
//

#ifndef CIRSIM_LOCK_TIMER_CFG_H
#define CIRSIM_LOCK_TIMER_CFG_H

#include <vector>

#include "entity_cfg.h"
#include "time_span.h"

namespace cirsim {

class LockTimerCfg : public EntityCfg {
public:
    explicit LockTimerCfg(std::string id, std::size_t n_cycle_iterations,
                          std::vector<TimeSpan> cell_lock_spans,
                          std::vector<TimeSpan> grid_lock_spans);

    ~LockTimerCfg() override;

    const std::size_t n_cycle_iterations_;
    const std::vector<TimeSpan> cell_lock_spans_;
    const std::vector<TimeSpan> grid_lock_spans_;
};

}

#endif //CIRSIM_LOCK_TIMER_CFG_H
