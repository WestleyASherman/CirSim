//
// Created by wsherman on 1/21/24.
//

#include "cell_dim.h"

namespace cirsim {

CellDim::CellDim(const CellDimCfg &cfg)
        : Entity(cfg),
          cell_dim_cfg_(cfg) {
}

CellDim::~CellDim()
= default;

} // namespace cirsim
