//
// Created by wsherman on 3/9/24.
//

#include "grid_bin.h"

namespace cirsim {

GridBin::GridBin(std::size_t bin_index_x, std::size_t bin_index_y,
                 const Vec &pos_min, const Vec &pos_max)
        : bin_index_x_(bin_index_x),
          bin_index_y_(bin_index_y),
          pos_min_(pos_min),
          pos_max_(pos_max),
          count_(0) {
}

GridBin::~GridBin()
= default;

void GridBin::IncrementCount() {
    ++count_;
}

} // namespace cirsim
