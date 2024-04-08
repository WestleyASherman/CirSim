//
// Created by wsherman on 3/10/24.
//

#include "plot_factory.h"

namespace cirsim {

PlotFactory::PlotFactory(Window &window, const Simulation &sim)
        : window_(window),
          sim_(sim) {
}

PlotFactory::~PlotFactory()
= default;

std::vector<std::shared_ptr<GridCountPlot>>
PlotFactory::CreateGridCountPlots() const {
    std::vector<std::shared_ptr<GridCountPlot>> plots;
    plots.reserve(sim_.bin_grids_.size());

    for (const BinGrid &bin_grid: sim_.bin_grids_) {
        plots.emplace_back(std::make_shared<GridCountPlot>(window_, bin_grid));
    }

    return plots;
}

} // namespace cirsim
