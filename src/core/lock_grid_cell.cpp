//
// Created by wsherman on 2/4/24.
//

#include "lock_grid_cell.h"

#include "lock_grid.h"

namespace cirsim {

LockGridCell::LockGridCell(std::size_t cell_index_x, std::size_t cell_index_y,
                           const Vec &cell_min, const Vec &cell_max,
                           bool is_open)
        : cell_index_x_(cell_index_x),
          cell_index_y_(cell_index_y),
          cell_min_(cell_min),
          cell_max_(cell_max),
          is_open_(is_open),
          parent_grid_(nullptr),
          cell_beyond_min_x_(nullptr),
          cell_beyond_min_y_(nullptr),
          cell_beyond_max_x_(nullptr),
          cell_beyond_max_y_(nullptr) {
}

LockGridCell::~LockGridCell()
= default;

bool LockGridCell::AtomsCanExitCell() const {
    return !(parent_grid_->IsLocked());
}

bool LockGridCell::AtomsCanEnterCell() const {
    return is_open_ && !(parent_grid_->IsLocked());
}

} // namespace cirsim
