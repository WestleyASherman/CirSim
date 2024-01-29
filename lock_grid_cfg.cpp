//
// Created by wsherman on 1/28/24.
//

#include "lock_grid_cfg.h"

#include <utility>

namespace cirsim {

LockGridCfg::LockGridCfg(std::string id, std::string lock_timer_id)
        : EntityCfg(std::move(id)),
          lock_timer_id_(std::move(lock_timer_id)) {
}

LockGridCfg::~LockGridCfg()
= default;

} // namespace cirsim
