//
// Created by wsherman on 3/9/24.
//

#ifndef CIRSIM_GRID_COUNT_PLOT_H
#define CIRSIM_GRID_COUNT_PLOT_H

#include "grid_plot.h"

namespace cirsim {

class GridCountPlot : public GridPlot {
public:
    explicit GridCountPlot(Window &window, const BinGrid &bin_grid);

    ~GridCountPlot() override;

    std::string GetName() const override;

protected:

    bool on_draw(const Cairo::RefPtr<Cairo::Context> &cr) override;

    void DrawPlot(const Cairo::RefPtr<Cairo::Context> &cr,
                  const SimToPix &pix) const;

    void DrawGridBin(const Cairo::RefPtr<Cairo::Context> &cr,
                     const SimToPix &pix, const GridBin &grid_bin) const;

    const std::string name_;
};

} // namespace cirsim

#endif //CIRSIM_GRID_COUNT_PLOT_H
