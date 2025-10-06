//
// Created by wsherman on 3/9/24.
//

#include "bin_grid_cfg.h"

#include <utility>

namespace cirsim {

BinGridCfg::BinGridCfg(std::string id, std::string name,
                       std::vector<std::string> cell_atom_ids,
                       std::vector<std::string> grid_atom_ids,
                       std::size_t n_cells_x, std::size_t n_cells_y,
                       const Vec& grid_min, const Vec& grid_max,
                       long grid_lock_iteration)
    : BinGridCfg(std::move(id), std::move(name),
                 std::move(cell_atom_ids),
                 std::move(grid_atom_ids),
                 n_cells_x, n_cells_y,
                 grid_min, grid_max,
                 std::vector<long>{grid_lock_iteration},
                 RelCountType::SINGLE_COUNT) {
}

BinGridCfg::BinGridCfg(std::string id, std::string name,
                       std::vector<std::string> cell_atom_ids,
                       std::vector<std::string> grid_atom_ids,
                       std::size_t n_cells_x, std::size_t n_cells_y,
                       const Vec& grid_min, const Vec& grid_max,
                       std::vector<long> grid_lock_iterations,
                       RelCountType rel_count_type)
    : EntityCfg(std::move(id)),
      name_(std::move(name)),
      cell_atom_ids_(std::move(cell_atom_ids)),
      grid_atom_ids_(std::move(grid_atom_ids)),
      n_cells_x_(n_cells_x),
      n_cells_y_(n_cells_y),
      grid_min_(grid_min),
      grid_max_(grid_max),
      grid_lock_iterations_(std::move(grid_lock_iterations)),
      rel_count_type_(rel_count_type) {
}

BinGridCfg::~BinGridCfg()
= default;

} // namespace cirsim
