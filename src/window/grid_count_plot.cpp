//
// Created by wsherman on 3/9/24.
//

#include "grid_count_plot.h"
#include "rgb_color.h"

namespace cirsim {

GridCountPlot::GridCountPlot(Window& window, const BinGrid& bin_grid)
    : GridPlot(window, bin_grid),
      name_(CreateName(bin_grid.GetName(), "Count")) {
}

GridCountPlot::~GridCountPlot()
= default;

std::string GridCountPlot::GetName() const {
    return name_;
}

bool GridCountPlot::on_draw(const Cairo::RefPtr<Cairo::Context>& cr) {
    SimToPix pix = EstablishSimToPix();

    DrawBackground(cr, pix);

    DrawPlot(cr, pix);

    return true;
}

void GridCountPlot::DrawPlot(const Cairo::RefPtr<Cairo::Context>& cr,
                             const SimToPix& pix) const {

    for (const GridBin& grid_bin : bin_grid_.GetAllBins()) {
        if (grid_bin.count_ > 0) {
            DrawGridBin(cr, pix, grid_bin);
        }
    }
}

void GridCountPlot::DrawGridBin(const Cairo::RefPtr<Cairo::Context>& cr,
                                const SimToPix& pix, const GridBin& grid_bin) const {
    double pos_min_x = grid_bin.pos_min_.x().get_d();
    double pos_min_y = grid_bin.pos_min_.y().get_d();
    double pos_max_x = grid_bin.pos_max_.x().get_d();
    double pos_max_y = grid_bin.pos_max_.y().get_d();

    auto n_all_bins = static_cast<std::size_t>(0.7 * static_cast<double>(bin_grid_.GetAllBins().size()));
    std::size_t total_count = bin_grid_.GetTotalBin().count_;
    std::size_t bin_count = grid_bin.count_;

    if (total_count == 0) {
        cr->set_source_rgb(0.3, 0.3, 0.3);
    } else {
        double total_count_per_bin = static_cast<double>(total_count) / static_cast<double>(n_all_bins);
        double relative_bin_count = static_cast<double>(bin_count) / total_count_per_bin;
        double hue = 1.0 / 3.0 - 0.7 * std::log(relative_bin_count);
        hue = std::max(0.0, std::min(hue, 2.0 / 3.0));
        RgbColor color = RgbColor::FromHsv(hue, 1.0, 1.0);
        cr->set_source_rgb(color.red_, color.green_, color.blue_);
    }

    FillRectangle(cr, pix,
                  pos_min_x, pos_max_x,
                  pos_min_y, pos_max_y);
}

} // namespace cirsim
