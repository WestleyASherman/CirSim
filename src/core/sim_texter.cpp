//
// Created by wsherman on 1/20/24.
//

#include "sim_texter.h"

#include "rel_count_type.h"
#include "simulation.h"

#include <sstream>
#include <iomanip>

namespace cirsim {

SimTexter::SimTexter(Simulation& sim)
    : sim_(sim) {
}

SimTexter::~SimTexter()
= default;

std::string SimTexter::Text() const {
    std::stringstream ss;

    for (BinGrid& bin_grid : sim_.bin_grids_) {
        RelCountType rel_count_type = bin_grid.GetRelCountType();
        constexpr int count_width = 7;

        ss << bin_grid.GetName() << std::endl;
        ss << "   :";
        for (std::size_t index_x = 0; index_x < bin_grid.n_cells_x_; ++index_x) {
            ss << " " << std::setw(count_width) << index_x;
        }
        ss << std::endl;

        for (long index_y = static_cast<long>(bin_grid.n_cells_y_) - 1; index_y >= 0; --index_y) {
            ss << std::setw(3) << index_y << ":";
            for (std::size_t index_x = 0; index_x < bin_grid.n_cells_x_; ++index_x) {
                GridBin& grid_bin = bin_grid.GetBin(index_x, index_y);
                switch (rel_count_type) {
                    case RelCountType::SINGLE_COUNT:
                        ss << " " << std::setw(count_width) << grid_bin.lock_iter_counts_[0];
                        break;
                    case RelCountType::LOG_RATIO:
                        ss << " " << std::right << std::setw(count_width) << grid_bin.lock_iter_counts_[0]
                            << "/" << std::left << std::setw(count_width) << grid_bin.lock_iter_counts_[1];
                        break;
                    default:
                        throw RelCount::TypeException(rel_count_type, "Text: counts");
                }
            }
            ss << std::endl;
        }
        ss << std::endl;
    }
    return ss.str();
}

} // namespace cirsim
