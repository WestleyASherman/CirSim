//
// Created by wsherman on 1/21/24.
//

#include "cell.h"

namespace cirsim {

Cell::Cell(const CellCfg &cfg)
        : Entity(cfg),
          cell_cfg_(cfg) {
}

Cell::~Cell()
= default;

} // namespace cirsim
