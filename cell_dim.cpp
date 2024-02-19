//
// Created by wsherman on 1/21/24.
//

#include <gmpxx.h>
#include <cmath>
#include <iostream>

#include "cell_dim.h"

#include "mpf_util.h"

namespace cirsim {

CellDim::CellDim(const CellDimCfg &cfg)
        : Entity(cfg),
          cell_dim_cfg_(cfg),
          dirs_by_index_(CreateDirsByIndex(cfg)) {
}

CellDim::~CellDim()
= default;

Vec CellDim::GetRevPoint(std::size_t cell_index,
                         const mpf_class &radius) const {
    return GetPoint(cell_index, radius, 0);
}

Vec CellDim::GetCenPoint(std::size_t cell_index,
                         const mpf_class &radius) const {
    return GetPoint(cell_index, radius, 1);
}

Vec CellDim::GetFwdPoint(std::size_t cell_index,
                         const mpf_class &radius) const {
    return GetPoint(cell_index, radius, 2);
}

Vec CellDim::GetPistonDir(std::size_t cell_index) const {
    std::size_t dir_offset = 1;
    std::size_t dir_index = (2 * cell_index + dir_offset) % dirs_by_index_.size();
    return dirs_by_index_[dir_index];
}

Vec CellDim::GetPistonRod(std::size_t cell_index,
                          const mpf_class &piston_len) const {
    return GetCenPoint(cell_index, piston_len);
}

[[nodiscard]] Vec CellDim::GetPoint(std::size_t cell_index,
                                    const mpf_class &radius,
                                    std::size_t dir_offset) const {
    std::size_t dir_index = (2 * cell_index + dir_offset) % dirs_by_index_.size();
    const Vec &dir = dirs_by_index_[dir_index];
    return Vec::Scale(radius, dir);
}

std::vector<Vec> CellDim::CreateDirsByIndex(const CellDimCfg &cfg) {
    std::size_t n_dirs = 2 * cfg.n_cells_;
    std::vector<Vec> dirs;
    dirs.reserve(n_dirs);

    long double index_to_angle = 2.0l * M_PIl / ((long double) n_dirs);
    for (std::size_t cell_index = 0; cell_index < n_dirs; ++cell_index) {
        long double angle = index_to_angle * ((long double) cell_index);
        std::string x_str = MpfUtil::longDblToStr(sinl(angle));
        std::string y_str = MpfUtil::longDblToStr(cosl(angle));
        mpf_class x(x_str);
        mpf_class y(y_str);
        mpf_class len = sqrt(x * x + y * y);
        x /= len;
        y /= len;
        dirs.emplace_back(x, y);
    }

    return dirs;
}

} // namespace cirsim
