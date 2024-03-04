//
// Created by wsherman on 2/24/24.
//

#include "col_cell_atom_piston.h"
#include "col_vel_pair.h"

#include <utility>

namespace cirsim {

ColCellAtomPiston::ColCellAtomPiston(mpf_class next_collision_time, CellAtom &cell_atom,
                                     LockCell &lock_cell)
        : ColNext(std::move(next_collision_time)),
          cell_atom_(cell_atom),
          lock_cell_(lock_cell) {
}

ColCellAtomPiston::~ColCellAtomPiston()
= default;

std::string ColCellAtomPiston::ColName() const {
    return "ColCellAtomPiston";
}

void ColCellAtomPiston::Apply(const ColApplyEnv &env) {
    const mpf_class &cell_atom_mass = cell_atom_.mass_;
    const mpf_class &piston_mass = lock_cell_.GetPistonMass();
    if (cell_atom_mass == piston_mass) {
        const mpf_class tmp_vel = lock_cell_.GetPistonVel();
        lock_cell_.SetPistonVel(cell_atom_.vel_);
        cell_atom_.vel_ = tmp_vel;
    } else {
        const mpf_class piston_vel = lock_cell_.GetPistonVel();
        ColVelPair vel_pair = ColVelPair::Collide(
                cell_atom_mass, piston_mass,
                cell_atom_.vel_, piston_vel
        );
        cell_atom_.vel_ = vel_pair.v1_;
        lock_cell_.SetPistonVel(vel_pair.v2_);
    }
}

} // namespace cirsim
