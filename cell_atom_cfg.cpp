//
// Created by wsherman on 1/28/24.
//

#include "cell_atom_cfg.h"

#include <utility>

namespace cirsim {

CellAtomCfg::CellAtomCfg(std::string id)
        : AtomCfg(std::move(id)) {
}

CellAtomCfg::~CellAtomCfg()
= default;

} // namespace cirsim
