//
// Created by wsherman on 1/28/24.
//

#include "cell_atom_cfg.h"

#include <utility>

namespace cirsim {

CellAtomCfg::CellAtomCfg(std::string id, std::string mass, std::size_t cell_index,
                         std::string pos, std::string vel)
        : AtomCfg(std::move(id)),
          mass_(std::move(mass)),
          cell_index_(cell_index),
          pos_(std::move(pos)),
          vel_(std::move(vel)) {
}

CellAtomCfg::~CellAtomCfg()
= default;

} // namespace cirsim
