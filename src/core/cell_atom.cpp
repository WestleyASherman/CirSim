//
// Created by wsherman on 1/28/24.
//

#include "cell_atom.h"
#include "mpf_const.h"

namespace cirsim {

CellAtom::CellAtom(const CellAtomCfg &cfg, LockCell *lock_cell)
        : Atom(cfg),
          cell_atom_cfg_(cfg),
          mass_(cfg.mass_),
          lock_cell_(lock_cell),
          pos_(cfg.pos_),
          vel_(cfg.vel_) {
}

CellAtom::~CellAtom()
= default;

mpf_class CellAtom::CalcKinEnergy() const {
    return MpfConst::half() * mass_ * vel_ * vel_;
}

void CellAtom::MovePosByTime(const mpf_class &time_increment) {
    pos_ += time_increment * vel_;
}

} // namespace cirsim
