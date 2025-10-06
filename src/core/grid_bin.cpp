//
// Created by wsherman on 3/9/24.
//

#include "grid_bin.h"

namespace cirsim {

GridBin::GridBin(std::size_t bin_index_x, std::size_t bin_index_y,
                 const Vec& pos_min, const Vec& pos_max,
                 std::size_t n_lock_iter_counts)
    : bin_index_x_(bin_index_x),
      bin_index_y_(bin_index_y),
      pos_min_(pos_min),
      pos_max_(pos_max),
      lock_iter_counts_(n_lock_iter_counts, 0) {
}

GridBin::~GridBin()
= default;

void GridBin::IncrementCount(std::size_t lock_iter_index) {
    ++(lock_iter_counts_[lock_iter_index]);
}

} // namespace cirsim
