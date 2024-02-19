//
// Created by wsherman on 1/28/24.
//

#include "cell_atom.h"

namespace cirsim {

CellAtom::CellAtom(const CellAtomCfg &cfg)
        : Atom(cfg),
          cell_atom_cfg_(cfg),
          cell_index_(cfg.cell_index_),
          pos_(cfg.pos_),
          vel_(cfg.vel_) {
}

CellAtom::~CellAtom()
= default;

} // namespace cirsim
