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
                     const Vec& pos_min, const Vec& pos_max);

    virtual ~GridBin();

    void IncrementCount();

    // cell indexes
    const std::size_t bin_index_x_;
    const std::size_t bin_index_y_;
    // cell boundaries
    const Vec pos_min_;
    const Vec pos_max_;
    //
    std::size_t count_;
};

} // namespace cirsim

#endif //CIRSIM_GRID_BIN_H
