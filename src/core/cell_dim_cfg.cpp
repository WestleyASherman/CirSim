//
// Created by wsherman on 1/21/24.
//

#include "cell_dim_cfg.h"

namespace cirsim {

CellDimCfg::CellDimCfg(std::string id, std::size_t n_cells)
        : EntityCfg(std::move(id)),
          n_cells_(n_cells) {
}

CellDimCfg::~CellDimCfg()
= default;

} // namespace cirsim
