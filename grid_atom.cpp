//
// Created by wsherman on 1/28/24.
//

#include "grid_atom.h"

namespace cirsim {

GridAtom::GridAtom(const GridAtomCfg &cfg)
        : Atom(cfg),
          grid_atom_cfg_(cfg),
          mass_(cfg.mass_),
          pos_(cfg.pos_),
          vel_(cfg.vel_) {
}

GridAtom::~GridAtom()
= default;

void GridAtom::MovePosByTime(const mpf_class &time_increment) {
    pos_ = Vec::Add(pos_, Vec::Scale(time_increment, vel_));
}

} // namespace cirsim
