//
// Created by wsherman on 1/28/24.
//

#include "atom.h"

namespace cirsim {

Atom::Atom(const AtomCfg &cfg)
        : Entity(cfg),
          atom_cfg_(cfg),
          half_("0.5") {
}

Atom::~Atom()
= default;

} // namespace cirsim
