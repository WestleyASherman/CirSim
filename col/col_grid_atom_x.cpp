//
// Created by wsherman on 2/24/24.
//

#include "col_grid_atom_x.h"
#include "col_cell_atom_piston.h"
#include "col_vel_pair.h"
#include "../mpf_const.h"

#include <utility>

namespace cirsim {

ColGridAtomX::ColGridAtomX(mpf_class next_collision_time, GridAtom &grid_atom)
        : ColNext(std::move(next_collision_time)),
          grid_atom_(grid_atom) {
}

ColGridAtomX::~ColGridAtomX()
= default;

std::string ColGridAtomX::ColName() const {
    return "ColGridAtomX";
}

void ColGridAtomX::Apply(const ColApplyEnv &env) {
    LockGridCell *next_cell = nullptr;
    if (grid_atom_.grid_cell_->AtomsCanExitCell()) {
        next_cell = grid_atom_.vel_.x() < MpfConst::zero()
                    ? grid_atom_.grid_cell_->cell_beyond_min_x_
                    : grid_atom_.grid_cell_->cell_beyond_max_x_;
    }
    if (next_cell != nullptr && next_cell->AtomsCanEnterCell()) {
        grid_atom_.grid_cell_ = next_cell;
    } else {
        grid_atom_.vel_ = grid_atom_.vel_.DeriveNegX();
    }
}

} // namespace cirsim
