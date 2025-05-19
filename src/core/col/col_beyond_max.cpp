//
// Created by wsherman on 2/19/24.
//

#include "col_beyond_max.h"

#include <utility>
#include <sstream>

namespace cirsim {

ColGasBeyondMax::ColGasBeyondMax(mpf_class next_collision_time, const LockCell &lock_cell,
                                 CellAtom &cell_atom, LockCell *lock_cell_beyond)
        : ColNext(std::move(next_collision_time)),
          lock_cell_(lock_cell),
          cell_atom_(cell_atom),
          lock_cell_beyond_(lock_cell_beyond) {
}

ColGasBeyondMax::~ColGasBeyondMax()
= default;

std::string ColGasBeyondMax::ColName() const {
    return "ColGasBeyondMax";
}

std::string ColGasBeyondMax::ColDetails() const {
    std::ostringstream ss;
    ss << "("
       << " lock_cell_index=" << lock_cell_.cell_index_
       << " cell_atom_pos=" << cell_atom_.pos_
       << " cell_atom_vel=" << cell_atom_.vel_
       << ")";
    return ss.str();
}

void ColGasBeyondMax::Apply(const ColApplyEnv &env) {
    cell_atom_.vel_ = -(cell_atom_.vel_);
    if (!lock_cell_.IsCellLocked()) {
        cell_atom_.lock_cell_ = lock_cell_beyond_;
    }
}

} // namespace cirsim
