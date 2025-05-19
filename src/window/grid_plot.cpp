//
// Created by wsherman on 3/9/24.
//

#include "grid_plot.h"

namespace cirsim {

GridPlot::GridPlot(Window &window, const BinGrid &bin_grid)
        : Plot(window),
          bin_grid_(bin_grid) {
}

GridPlot::~GridPlot()
= default;

} // namespace cirsim
