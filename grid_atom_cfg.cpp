//
// Created by wsherman on 1/28/24.
//

#include "grid_atom_cfg.h"

#include <utility>

namespace cirsim {

GridAtomCfg::GridAtomCfg(std::string id)
        : AtomCfg(std::move(id)) {
}

GridAtomCfg::~GridAtomCfg()
= default;

} // namespace cirsim
