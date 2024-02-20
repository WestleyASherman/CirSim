//
// Created by wsherman on 2/19/24.
//

#include "col_beyond_max.h"

#include <utility>

namespace cirsim {

ColGasBeyondMax::ColGasBeyondMax(mpf_class next_collision_time, CellAtom &cell_atom,
                                 std::size_t cell_index_beyond)
        : ColNext(std::move(next_collision_time)),
          cell_atom_(cell_atom),
          cell_index_beyond_(cell_index_beyond) {
}

ColGasBeyondMax::~ColGasBeyondMax()
= default;

void ColGasBeyondMax::Apply(const ColApplyEnv &env) {
    cell_atom_.vel_ = -(cell_atom_.vel_);
    cell_atom_.cell_index_ = cell_index_beyond_;
}

} // namespace cirsim
