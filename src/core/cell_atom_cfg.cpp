//
// Created by wsherman on 1/28/24.
//

#include "cell_atom_cfg.h"

#include <utility>

namespace cirsim {

CellAtomCfg::CellAtomCfg(std::string id, std::string mass,
                         std::string starting_cell_id,
                         std::string pos, std::string vel)
        : AtomCfg(std::move(id)),
          mass_(std::move(mass)),
          starting_cell_id_(std::move(starting_cell_id)),
          pos_(std::move(pos)),
          vel_(std::move(vel)) {
}

CellAtomCfg::~CellAtomCfg()
= default;

} // namespace cirsim
