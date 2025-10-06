//
// Created by wsherman on 3/9/24.
//

#include "bin_grid.h"

#include <utility>
#include <cmath>

namespace cirsim {

BinGrid::BinGrid(const BinGridCfg& cfg,
                 std::vector<CellAtom*> cell_atoms,
                 std::vector<GridAtom*> grid_atoms)
    : Entity(cfg),
      n_cells_x_(cfg.n_cells_x_),
      n_cells_y_(cfg.n_cells_y_),
      bin_grid_cfg_(cfg),
      max_cell_index_x_(static_cast<long>(n_cells_x_ - 1)),
      max_cell_index_y_(static_cast<long>(n_cells_y_ - 1)),
      grid_min_(cfg.grid_min_),
      grid_max_(cfg.grid_max_),
      pos_to_index_(CalcPosToIndex(cfg)),
      grid_lock_iterations_(cfg.grid_lock_iterations_),
      cell_atoms_(std::move(cell_atoms)),
      grid_atoms_(std::move(grid_atoms)),
      total_bin_(CreateTotalBin(cfg)),
      all_bins_(CreateAllBins(cfg)) {
}

BinGrid::~BinGrid()
= default;

std::string BinGrid::GetName() const {
    return bin_grid_cfg_.name_;
}

RelCountType BinGrid::GetRelCountType() const {
    return bin_grid_cfg_.rel_count_type_;
}

const GridBin& BinGrid::GetTotalBin() const {
    return total_bin_;
}

const std::vector<GridBin>& BinGrid::GetAllBins() const {
    return all_bins_;
}

GridBin& BinGrid::DecideBin(const Vec& pos) {
    return GetBin(
        DecideBinIndexX(pos.x()),
        DecideBinIndexY(pos.y())
    );
}

GridBin& BinGrid::GetBin(std::size_t index_x, std::size_t index_y) {
    return all_bins_[CalcBinIndex(index_x, index_y)];
}

std::size_t BinGrid::CalcBinIndex(std::size_t index_x, std::size_t index_y) const {
    if (index_x >= n_cells_x_ || index_y >= n_cells_y_) {
        throw std::invalid_argument("BinGrid::GetBin(): out or range");
    }
    return n_cells_y_ * index_x + index_y;
}

std::size_t BinGrid::DecideBinIndexX(const mpf_class& pos_x) const {
    mpf_class index_f = pos_to_index_.x() * (pos_x - grid_min_.x());
    long index_i = static_cast<long>(std::floor(index_f.get_d()));
    return static_cast<std::size_t>(std::max(0L, std::min(index_i, max_cell_index_x_)));
}

std::size_t BinGrid::DecideBinIndexY(const mpf_class& pos_y) const {
    mpf_class index_f = pos_to_index_.y() * (pos_y - grid_min_.y());
    long index_i = static_cast<long>(std::floor(index_f.get_d()));
    return static_cast<std::size_t>(std::max(0L, std::min(index_i, max_cell_index_y_)));
}

void BinGrid::CountTimeStep() {
    for (const CellAtom* cell_atom : cell_atoms_) {
        LockCell& lock_cell = *(cell_atom->lock_cell_);
        const Mtx& piston_rot = lock_cell.piston_rot_;
        for (const GridAtom* grid_atom : grid_atoms_) {
            const LockTimer& lock_timer = grid_atom->grid_cell_->parent_grid_->lock_timer_;
            const std::size_t n_lock_iter = grid_lock_iterations_.size();
            for (std::size_t lock_iter_index = 0; lock_iter_index < n_lock_iter; ++lock_iter_index) {
                const long grid_lock_iteration = grid_lock_iterations_[lock_iter_index];
                if (lock_timer.IsGridLockIteration(grid_lock_iteration)) {
                    Vec bin_grid_pos = piston_rot.Mul(grid_atom->pos_);
                    GridBin& grid_bin = DecideBin(bin_grid_pos);
                    grid_bin.IncrementCount(lock_iter_index);
                    total_bin_.IncrementCount(lock_iter_index);
                }
            }
        }
    }
}

Vec BinGrid::CalcPosToIndex(const BinGridCfg& cfg) {
    mpf_class pos_to_index_x = CalcPosToIndex(
        cfg.n_cells_x_, cfg.grid_min_.x(), cfg.grid_max_.x()
    );
    mpf_class pos_to_index_y = CalcPosToIndex(
        cfg.n_cells_y_, cfg.grid_min_.y(), cfg.grid_max_.y()
    );
    return Vec(pos_to_index_x, pos_to_index_y);
}

mpf_class BinGrid::CalcPosToIndex(std::size_t n_cells,
                                  const mpf_class& grid_min,
                                  const mpf_class& grid_max) {
    if (n_cells == 0) {
        throw std::invalid_argument("BinGrid::CalcPosToIndex(): n_cells == 0");
    }
    return mpf_class(n_cells) / (grid_max - grid_min);
}

GridBin BinGrid::CreateTotalBin(const BinGridCfg& cfg) {
    return GridBin(
        cfg.n_cells_x_, cfg.n_cells_y_,
        cfg.grid_min_, cfg.grid_max_,
        cfg.grid_lock_iterations_.size()
    );
}

std::vector<GridBin> BinGrid::CreateAllBins(const BinGridCfg& cfg) {
    std::size_t n_cells = cfg.n_cells_x_ * cfg.n_cells_y_;
    std::vector<GridBin> all_bins;
    all_bins.reserve(n_cells);

    if (cfg.n_cells_x_ > 0 && cfg.n_cells_y_ > 0) {
        const mpf_class& grid_min_x = cfg.grid_min_.x();
        const mpf_class& grid_min_y = cfg.grid_min_.y();
        mpf_class grid_width = cfg.grid_max_.x() - cfg.grid_min_.x();
        mpf_class grid_height = cfg.grid_max_.y() - cfg.grid_min_.y();
        mpf_class cell_width = grid_width / mpf_class(cfg.n_cells_x_);
        mpf_class cell_height = grid_height / mpf_class(cfg.n_cells_y_);

        for (std::size_t cell_index_x = 0; cell_index_x < cfg.n_cells_x_; ++cell_index_x) {
            mpf_class cell_min_x = mpf_class(cell_index_x) * cell_width + grid_min_x;
            mpf_class cell_max_x = mpf_class(cell_index_x + 1) * cell_width + grid_min_x;
            for (std::size_t cell_index_y = 0; cell_index_y < cfg.n_cells_y_; ++cell_index_y) {
                mpf_class cell_min_y = mpf_class(cell_index_y) * cell_height + grid_min_y;
                mpf_class cell_max_y = mpf_class(cell_index_y + 1) * cell_height + grid_min_y;

                Vec cell_min(cell_min_x, cell_min_y);
                Vec cell_max(cell_max_x, cell_max_y);
                all_bins.emplace_back(
                    cell_index_x, cell_index_x,
                    cell_min, cell_max,
                    cfg.grid_lock_iterations_.size()
                );
            }
        }
    }

    return all_bins;
}

} // namespace cirsim
