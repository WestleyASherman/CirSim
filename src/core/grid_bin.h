//
// Created by wsherman on 3/9/24.
//

#ifndef CIRSIM_GRID_BIN_H
#define CIRSIM_GRID_BIN_H

#include "vec.h"

namespace cirsim {

class GridBin {
public:
    explicit GridBin(std::size_t bin_index_x, std::size_t bin_index_y,
                     const Vec& pos_min, const Vec& pos_max,
                     std::size_t n_lock_iter_counts);

    virtual ~GridBin();

    void IncrementCount(std::size_t lock_iter_index);

    // cell indexes
    const std::size_t bin_index_x_;
    const std::size_t bin_index_y_;
    // cell boundaries
    const Vec pos_min_;
    const Vec pos_max_;
    //
    std::vector<std::size_t> lock_iter_counts_;
};

} // namespace cirsim

#endif //CIRSIM_GRID_BIN_H
