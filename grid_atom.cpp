//
// Created by wsherman on 1/28/24.
//

#include "grid_atom.h"

namespace cirsim {

GridAtom::GridAtom(const GridAtomCfg &cfg)
        : Atom(cfg),
          grid_atom_cfg_(cfg),
          pos_(cfg.pos_),
          vel_(cfg.vel_) {
}

GridAtom::~GridAtom()
= default;

} // namespace cirsim
