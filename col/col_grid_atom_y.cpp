//
// Created by wsherman on 3/2/24.
//

#include "col_grid_atom_y.h"
#include "col_cell_atom_piston.h"
#include "col_vel_pair.h"
#include "../mpf_const.h"

#include <utility>
#include <sstream>

namespace cirsim {

ColGridAtomY::ColGridAtomY(mpf_class next_collision_time, GridAtom &grid_atom)
        : ColNext(std::move(next_collision_time)),
          grid_atom_(grid_atom) {
}

ColGridAtomY::~ColGridAtomY()
= default;

std::string ColGridAtomY::ColName() const {
    return "ColGridAtomY";
}

std::string ColGridAtomY::ColDetails() const {
    std::ostringstream ss;
    ss << "("
       << " cell.x=" << grid_atom_.grid_cell_->cell_index_x_
       << " cell.y=" << grid_atom_.grid_cell_->cell_index_y_
       << " pos.x=" << grid_atom_.pos_.x()
       << " pos.y=" << grid_atom_.pos_.y()
       << " vel.x=" << grid_atom_.vel_.x()
       << " vel.y=" << grid_atom_.vel_.y()
       << ")";
    return ss.str();
}

void ColGridAtomY::Apply(const ColApplyEnv &env) {
    LockGridCell *next_cell = nullptr;
    if (grid_atom_.grid_cell_->AtomsCanExitCell()) {
        next_cell = grid_atom_.vel_.y() < MpfConst::zero()
                    ? grid_atom_.grid_cell_->cell_beyond_min_y_
                    : grid_atom_.grid_cell_->cell_beyond_max_y_;
    }
    if (next_cell != nullptr && next_cell->AtomsCanEnterCell()) {
        grid_atom_.grid_cell_ = next_cell;
    } else {
        grid_atom_.vel_ = grid_atom_.vel_.DeriveNegY();
    }
}

} // namespace cirsim
