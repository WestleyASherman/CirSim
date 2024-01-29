//
// Created by wsherman on 1/28/24.
//

#include "lock_grid.h"

namespace cirsim {

LockGrid::LockGrid(const LockGridCfg &cfg)
        : Entity(cfg),
          lock_grid_cfg_(cfg) {
}

LockGrid::~LockGrid()
= default;

} // namespace cirsim
