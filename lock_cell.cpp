//
// Created by wsherman on 1/21/24.
//

#include "lock_cell.h"

namespace cirsim {

LockCell::LockCell(const LockCellCfg &cfg)
        : Cell(cfg),
          lock_cell_cfg_(cfg) {
}

LockCell::~LockCell()
= default;

} // namespace cirsim
