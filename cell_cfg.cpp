//
// Created by wsherman on 1/21/24.
//

#include "cell_cfg.h"

#include <utility>

namespace cirsim {

CellCfg::CellCfg(std::string id, std::size_t cell_index)
        : EntityCfg(std::move(id)),
          cell_index_(cell_index) {
}

CellCfg::~CellCfg()
= default;

} // namespace cirsim
