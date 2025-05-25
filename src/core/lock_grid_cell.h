//
// Created by wsherman on 2/4/24.
//

#ifndef CIRSIM_LOCK_GRID_CELL_H
#define CIRSIM_LOCK_GRID_CELL_H

#include <gmpxx.h>
#include "vec.h"

namespace cirsim {

class LockGrid;

class LockGridCell {
public:
    explicit LockGridCell(std::size_t cell_index_x, std::size_t cell_index_y,
                          const Vec& cell_min, const Vec& cell_max,
                          bool is_open);

    virtual ~LockGridCell();

    [[nodiscard]] bool AtomsCanExitCell() const;

    [[nodiscard]] bool AtomsCanEnterCell() const;

    // cell indexes
    const std::size_t cell_index_x_;
    const std::size_t cell_index_y_;
    // cell boundaries
    const Vec cell_min_;
    const Vec cell_max_;
    // accessible to atom
    const bool is_open_;
    // parent_grid
    LockGrid* parent_grid_;
    // neighboring cells
    LockGridCell* cell_beyond_min_x_;
    LockGridCell* cell_beyond_min_y_;
    LockGridCell* cell_beyond_max_x_;
    LockGridCell* cell_beyond_max_y_;
};

} // namespace cirsim

#endif //CIRSIM_LOCK_GRID_CELL_H
