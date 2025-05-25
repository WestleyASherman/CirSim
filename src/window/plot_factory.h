//
// Created by wsherman on 3/10/24.
//

#ifndef CIRSIM_PLOT_FACTORY_H
#define CIRSIM_PLOT_FACTORY_H

#include "simulation.h"
#include "grid_count_plot.h"

namespace cirsim {

class PlotFactory {
public:
    explicit PlotFactory(Window& window, const Simulation& sim);

    virtual ~PlotFactory();

    [[nodiscard]] std::vector<std::shared_ptr<GridCountPlot>>
    CreateGridCountPlots() const;

protected:
    Window& window_;
    const Simulation& sim_;

};

} // namespace cirsim

#endif //CIRSIM_PLOT_FACTORY_H
