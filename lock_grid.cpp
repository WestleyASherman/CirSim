//
// Created by wsherman on 1/28/24.
//

#include "lock_grid.h"

#include "usr_msg_error.h"
#include "lock_grid_cell.h"

namespace cirsim {

LockGrid::LockGrid(const LockGridCfg &cfg, const LockTimer &lock_timer)
        : Entity(cfg),
          lock_grid_cfg_(cfg),
          lock_timer_(lock_timer),
          x_boundaries_(CreateBoundaries(cfg.n_cells_x_,
                                         cfg.grid_min_.x(),
                                         cfg.grid_max_.x())),
          y_boundaries_(CreateBoundaries(cfg.n_cells_y_,
                                         cfg.grid_min_.y(),
                                         cfg.grid_max_.y())),
          all_cells_(CreateAllCells(cfg, x_boundaries_, y_boundaries_)),
          open_cells_(CreateOpenCells(all_cells_)) {
    ConnectCellsBeyond();
}

LockGrid::~LockGrid()
= default;

const mpf_class &LockGrid::GridMinX() const {
    return x_boundaries_.front();
}

const mpf_class &LockGrid::GridMinY() const {
    return y_boundaries_.front();
}

const mpf_class &LockGrid::GridMaxX() const {
    return x_boundaries_.back();
}

const mpf_class &LockGrid::GridMaxY() const {
    return y_boundaries_.back();
}

std::size_t LockGrid::CellIndex(std::size_t index_x, std::size_t index_y) const {
    return index_x * lock_grid_cfg_.n_cells_y_ + index_y;
}

bool LockGrid::IsLocked() const {
    return lock_timer_.IsGridLocked();
}

std::vector<mpf_class> LockGrid::CreateBoundaries(std::size_t n_cells,
                                                  const mpf_class &grid_min,
                                                  const mpf_class &grid_max) {
    std::vector<mpf_class> boundaries;
    boundaries.reserve(n_cells + 1);

    const mpf_class grid_inc = (grid_max - grid_min) / mpf_class(n_cells);

    for (std::size_t cell_index = 0; cell_index <= n_cells; ++cell_index) {
        mpf_class offset = mpf_class(cell_index) * grid_inc;
        boundaries.emplace_back(grid_min + offset);
    }

    return boundaries;
}

std::vector<LockGridCell> LockGrid::CreateAllCells(const LockGridCfg &cfg,
                                                   const std::vector<mpf_class> &x_boundaries,
                                                   const std::vector<mpf_class> &y_boundaries) {
    const std::size_t n_cells_x = cfg.n_cells_x_;
    const std::size_t n_cells_y = cfg.n_cells_y_;

    if (x_boundaries.size() - 1 != n_cells_x) {
        throw UsrMsgError("x_boundaries size mismatch");
    }
    if (y_boundaries.size() - 1 != n_cells_y) {
        throw UsrMsgError("y_boundaries size mismatch");
    }
    const mpf_class &grid_min_x = x_boundaries.front();
    const mpf_class &grid_min_y = y_boundaries.front();
    const mpf_class &grid_max_x = x_boundaries.back();
    const mpf_class &grid_max_y = y_boundaries.back();

    mpf_class half("0.5");
    mpf_class radius(cfg.radius_);
    mpf_class radius_sq = radius * radius;
    mpf_class grid_cen_x = half * (grid_min_x + grid_max_x);
    mpf_class grid_cen_y = half * (grid_min_y + grid_max_y);

    std::vector<LockGridCell> all_cells;
    all_cells.reserve(n_cells_x * n_cells_y);

    for (std::size_t cell_index_x = 0; cell_index_x < n_cells_x; ++cell_index_x) {
        for (std::size_t cell_index_y = 0; cell_index_y < n_cells_y; ++cell_index_y) {

            const mpf_class &cell_min_x = x_boundaries[cell_index_x];
            const mpf_class &cell_min_y = y_boundaries[cell_index_y];
            const mpf_class &cell_max_x = x_boundaries[cell_index_x + 1];
            const mpf_class &cell_max_y = y_boundaries[cell_index_y + 1];

            const mpf_class cell_cen_x = half * (cell_min_x + cell_max_x);
            const mpf_class cell_cen_y = half * (cell_min_y + cell_max_y);

            const mpf_class cell_offset_x = cell_cen_x - grid_cen_x;
            const mpf_class cell_offset_y = cell_cen_y - grid_cen_y;
            const mpf_class cell_offset_len_sq = cell_offset_x * cell_offset_x
                                                 + cell_offset_y * cell_offset_y;
            bool is_open = cell_offset_len_sq <= radius_sq;

            all_cells.emplace_back(cell_index_x, cell_index_y,
                                   Vec(cell_min_x, cell_min_y),
                                   Vec(cell_max_x, cell_max_y),
                                   is_open);
        }
    }

    return all_cells;
}

std::vector<std::reference_wrapper<LockGridCell>>
LockGrid::CreateOpenCells(std::vector<LockGridCell> &all_cells) {
    std::size_t n_open_cells = 0;
    for (const LockGridCell &cell: all_cells) {
        if (cell.is_open_) {
            ++n_open_cells;
        }
    }

    std::vector<std::reference_wrapper<LockGridCell>> open_cells;
    open_cells.reserve(n_open_cells);

    for (LockGridCell &cell: all_cells) {
        if (cell.is_open_) {
            open_cells.emplace_back(std::ref(cell));
        }
    }

    return open_cells;
}

void LockGrid::ConnectCellsBeyond() {
    const std::size_t n_cells_x = lock_grid_cfg_.n_cells_x_;
    const std::size_t n_cells_y = lock_grid_cfg_.n_cells_y_;

    for (std::size_t cell_index_x = 0; cell_index_x < n_cells_x; ++cell_index_x) {
        for (std::size_t cell_index_y = 0; cell_index_y < n_cells_y; ++cell_index_y) {
            std::size_t index_cen = CellIndex(cell_index_x, cell_index_y);
            LockGridCell &cell_cen = all_cells_[index_cen];
            if (cell_cen.cell_index_x_ != cell_index_x) {
                throw UsrMsgError("CellIndex mismatch (x)");
            }
            if (cell_cen.cell_index_y_ != cell_index_y) {
                throw UsrMsgError("CellIndex mismatch (y)");
            }

            if (cell_index_x > 0) {
                std::size_t index_min_x = CellIndex(cell_index_x - 1, cell_index_y);
                LockGridCell &cell_min_x = all_cells_[index_min_x];
                cell_cen.cell_beyond_min_x_ = &cell_min_x;
            }
            if (cell_index_y > 0) {
                std::size_t index_min_y = CellIndex(cell_index_x, cell_index_y - 1);
                LockGridCell &cell_min_y = all_cells_[index_min_y];
                cell_cen.cell_beyond_min_y_ = &cell_min_y;
            }
            if (cell_index_x < n_cells_x - 1) {
                std::size_t index_max_x = CellIndex(cell_index_x + 1, cell_index_y);
                LockGridCell &cell_max_x = all_cells_[index_max_x];
                cell_cen.cell_beyond_max_x_ = &cell_max_x;
            }
            if (cell_index_y < n_cells_y - 1) {
                std::size_t index_max_y = CellIndex(cell_index_x, cell_index_y + 1);
                LockGridCell &cell_max_y = all_cells_[index_max_y];
                cell_cen.cell_beyond_max_y_ = &cell_max_y;
            }
        }
    }
}

} // namespace cirsim
