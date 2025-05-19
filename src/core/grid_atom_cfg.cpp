//
// Created by wsherman on 1/28/24.
//

#include "grid_atom_cfg.h"

#include <utility>

namespace cirsim {

GridAtomCfg::GridAtomCfg(std::string id, std::string lock_grid_id,
                         std::string mass, const Vec &pos, const Vec &vel)
        : AtomCfg(std::move(id)),
          lock_grid_id_(std::move(lock_grid_id)),
          mass_(std::move(mass)),
          pos_(pos),
          vel_(vel) {
}

GridAtomCfg::~GridAtomCfg()
= default;

} // namespace cirsim
