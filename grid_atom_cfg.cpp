//
// Created by wsherman on 1/28/24.
//

#include "grid_atom_cfg.h"

#include <utility>

namespace cirsim {

GridAtomCfg::GridAtomCfg(std::string id, const Vec &pos, const Vec &vel)
        : AtomCfg(std::move(id)),
          pos_(pos),
          vel_(vel) {
}

GridAtomCfg::~GridAtomCfg()
= default;

} // namespace cirsim
