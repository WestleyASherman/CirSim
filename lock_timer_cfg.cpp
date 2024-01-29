//
// Created by wsherman on 1/27/24.
//

#include "lock_timer_cfg.h"

#include <utility>

namespace cirsim {

LockTimerCfg::LockTimerCfg(std::string id, std::size_t n_cycle_iterations,
                           std::vector<TimeSpan> cell_lock_spans,
                           std::vector<TimeSpan> grid_lock_spans)
        : EntityCfg(std::move(id)),
          n_cycle_iterations_(n_cycle_iterations),
          cell_lock_spans_(std::move(cell_lock_spans)),
          grid_lock_spans_(std::move(grid_lock_spans)) {
}

LockTimerCfg::~LockTimerCfg()
= default;

} // namespace cirsim
