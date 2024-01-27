//
// Created by wsherman on 1/21/24.
//

#include "lock_cell_cfg.h"

#include <utility>

namespace cirsim {

LockCellCfg::LockCellCfg(std::string id, std::size_t cell_index,
                         std::string lock_timer_id)
        : CellCfg(std::move(id), cell_index),
          lock_timer_id_(std::move(lock_timer_id)) {
}

LockCellCfg::~LockCellCfg()
= default;

} // namespace cirsim
