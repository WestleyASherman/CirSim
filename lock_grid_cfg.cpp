//
// Created by wsherman on 1/28/24.
//

#include "lock_grid_cfg.h"

#include <utility>

namespace cirsim {

LockGridCfg::LockGridCfg(std::string id, std::string lock_timer_id,
                         std::size_t n_cells_x, std::size_t n_cells_y,
                         const Vec &grid_min, const Vec &grid_max,
                         std::string radius)
        : EntityCfg(std::move(id)),
          lock_timer_id_(std::move(lock_timer_id)),
          n_cells_x_(n_cells_x),
          n_cells_y_(n_cells_y),
          grid_min_(grid_min),
          grid_max_(grid_max),
          radius_(std::move(radius)) {
}

LockGridCfg::~LockGridCfg()
= default;

} // namespace cirsim
