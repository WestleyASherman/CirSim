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
    switch (bin_grid_.GetRelCountType()) {
        case RelCountType::SINGLE_COUNT:
            DrawSingleCountPlot(cr, pix);
            break;
        case RelCountType::LOG_RATIO:
            DrawLogRatioPlot(cr, pix);
            break;
        default:
            throw RelCount::TypeException(bin_grid_.GetRelCountType(), "DrawPlot");
    }
}

void GridCountPlot::DrawSingleCountPlot(const Cairo::RefPtr<Cairo::Context>& cr,
                                        const SimToPix& pix) const {
    for (const GridBin& grid_bin : bin_grid_.GetAllBins()) {
        if (grid_bin.lock_iter_counts_[0] > 0) {
            DrawSingleCountGridBin(cr, pix, grid_bin);
        }
    }
}

void GridCountPlot::DrawLogRatioPlot(const Cairo::RefPtr<Cairo::Context>& cr,
                                     const SimToPix& pix) const {
    std::size_t max_count = 0;
    for (const GridBin& grid_bin : bin_grid_.GetAllBins()) {
        std::size_t count_numer = grid_bin.lock_iter_counts_[0];
        std::size_t count_denom = grid_bin.lock_iter_counts_[1];
        max_count = std::max(max_count, std::max(count_numer, count_denom));
    }
    std::size_t count_threshold = max_count / 100;

    double max_abs_log_ratio = 0.0;
    for (const GridBin& grid_bin : bin_grid_.GetAllBins()) {
        std::size_t count_numer = grid_bin.lock_iter_counts_[0];
        std::size_t count_denom = grid_bin.lock_iter_counts_[1];
        if (ShowLogRatioBin(count_numer, count_denom, count_threshold)) {
            double ratio = static_cast<double>(count_numer) / static_cast<double>(count_denom);
            double abs_log_ratio = std::abs(std::log(ratio));
            max_abs_log_ratio = std::max(max_abs_log_ratio, abs_log_ratio);
        }
    }

    if (max_abs_log_ratio > 0.0) {
        double log_ratio_scale = 0.5 / max_abs_log_ratio;
        for (const GridBin& grid_bin : bin_grid_.GetAllBins()) {
            std::size_t count_numer = grid_bin.lock_iter_counts_[0];
            std::size_t count_denom = grid_bin.lock_iter_counts_[1];
            if (ShowLogRatioBin(count_numer, count_denom, count_threshold)) {
                DrawLogRatioGridBin(cr, pix, grid_bin, log_ratio_scale);
            }
        }
    }
}

bool GridCountPlot::ShowLogRatioBin(std::size_t count_numer, std::size_t count_denom,
                                    std::size_t count_threshold) {
    return count_numer > 0 && count_denom > 0
        && (count_numer >= count_threshold || count_denom >= count_threshold);
}

void GridCountPlot::DrawSingleCountGridBin(const Cairo::RefPtr<Cairo::Context>& cr,
                                           const SimToPix& pix, const GridBin& grid_bin) const {
    double pos_min_x = grid_bin.pos_min_.x().get_d();
    double pos_min_y = grid_bin.pos_min_.y().get_d();
    double pos_max_x = grid_bin.pos_max_.x().get_d();
    double pos_max_y = grid_bin.pos_max_.y().get_d();

    auto n_all_bins = static_cast<std::size_t>(0.7 * static_cast<double>(bin_grid_.GetAllBins().size()));
    std::size_t total_count = bin_grid_.GetTotalBin().lock_iter_counts_[0];
    std::size_t bin_count = grid_bin.lock_iter_counts_[0];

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

void GridCountPlot::DrawLogRatioGridBin(const Cairo::RefPtr<Cairo::Context>& cr,
                                        const SimToPix& pix, const GridBin& grid_bin,
                                        double log_ratio_scale) {
    double pos_min_x = grid_bin.pos_min_.x().get_d();
    double pos_min_y = grid_bin.pos_min_.y().get_d();
    double pos_max_x = grid_bin.pos_max_.x().get_d();
    double pos_max_y = grid_bin.pos_max_.y().get_d();

    std::size_t count_numer = grid_bin.lock_iter_counts_[0];
    std::size_t count_denom = grid_bin.lock_iter_counts_[1];

    if (count_numer == 0 || count_denom == 0) {
        cr->set_source_rgb(0.3, 0.3, 0.3);
    } else {
        double ratio = static_cast<double>(count_numer) / static_cast<double>(count_denom);
        double log_ratio = std::log(ratio);
        double relative_count = 0.5 + log_ratio_scale * log_ratio;
        double hue = 2.0 / 3.0 * (1.0 - relative_count);
        hue = std::max(0.0, std::min(hue, 2.0 / 3.0));
        RgbColor color = RgbColor::FromHsv(hue, 1.0, 1.0);
        cr->set_source_rgb(color.red_, color.green_, color.blue_);
    }

    FillRectangle(cr, pix,
                  pos_min_x, pos_max_x,
                  pos_min_y, pos_max_y);
}

} // namespace cirsim
