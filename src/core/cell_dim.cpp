//
// Created by wsherman on 1/21/24.
//

#include <gmpxx.h>
#include <cmath>
#include <iostream>

#include "cell_dim.h"

#include "mpf_util.h"

namespace cirsim {
const std::size_t CellDim::DIR_OFFSET_REV = 0;
const std::size_t CellDim::DIR_OFFSET_CEN = 1;
const std::size_t CellDim::DIR_OFFSET_FWD = 2; // Same as REV of next cell.

CellDim::CellDim(const CellDimCfg& cfg)
    : Entity(cfg),
      cell_dim_cfg_(cfg),
      vertex_radius_scale_(CalcVertexRadiusScale(cfg)),
      dirs_by_index_(CreateDirsByIndex(cfg)) {
}

CellDim::~CellDim()
= default;

Vec CellDim::GetRevVertex(std::size_t cell_index,
                          const mpf_class& cell_radius) const {
    mpf_class vertex_radius(vertex_radius_scale_ * cell_radius);
    return GetPoint(cell_index, vertex_radius, DIR_OFFSET_REV);
}

Vec CellDim::GetFwdVertex(std::size_t cell_index,
                          const mpf_class& cell_radius) const {
    mpf_class vertex_radius(vertex_radius_scale_ * cell_radius);
    return GetPoint(cell_index, vertex_radius, DIR_OFFSET_FWD);
}

Vec CellDim::GetCellMidpoint(std::size_t cell_index,
                             const mpf_class& cell_radius) const {
    return GetPoint(cell_index, cell_radius, DIR_OFFSET_CEN);
}

Vec CellDim::GetPistonDir(std::size_t cell_index) const {
    std::size_t dir_index = (2 * cell_index + DIR_OFFSET_CEN) % dirs_by_index_.size();
    return dirs_by_index_[dir_index];
}

Vec CellDim::GetPistonRod(std::size_t cell_index,
                          const mpf_class& piston_len) const {
    return GetCellMidpoint(cell_index, piston_len);
}

[[nodiscard]] Vec CellDim::GetPoint(std::size_t cell_index,
                                    const mpf_class& radius,
                                    std::size_t dir_offset) const {
    std::size_t dir_index = (2 * cell_index + dir_offset) % dirs_by_index_.size();
    const Vec& dir = dirs_by_index_[dir_index];
    return Vec::Scale(radius, dir);
}

mpf_class CellDim::CalcVertexRadiusScale(const CellDimCfg& cfg) {
    std::size_t n_dirs = 2 * cfg.n_cells_;
    long double angle = 2.0l * M_PIl / static_cast<long double>(n_dirs);
    std::string cos_str = MpfUtil::longDblToStr(cosl(angle));
    return mpf_class("1.0") / mpf_class(cos_str);
}

std::vector<Vec> CellDim::CreateDirsByIndex(const CellDimCfg& cfg) {
    std::size_t n_dirs = 2 * cfg.n_cells_;
    std::vector<Vec> dirs;
    dirs.reserve(n_dirs);

    long double index_to_angle = 2.0l * M_PIl / static_cast<long double>(n_dirs);
    for (std::size_t cell_index = 0; cell_index < n_dirs; ++cell_index) {
        long double angle = index_to_angle * static_cast<long double>(cell_index);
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
