//
// Created by wsherman on 3/9/24.
//

#ifndef CIRSIM_GRID_PLOT_H
#define CIRSIM_GRID_PLOT_H

#include <string>
#include <memory>
#include "../core/bin_grid.h"
#include "plot.h"
#include "sim_to_pix.h"

namespace cirsim {

class GridPlot : public Plot {
public:
    explicit GridPlot(Window &window, const BinGrid &bin_grid);

    ~GridPlot() override;

protected:
    const BinGrid &bin_grid_;

};

} // namespace cirsim

#endif //CIRSIM_GRID_PLOT_H
