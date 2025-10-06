//
// Created by wsherman on 1/20/24.
//

#include "initial_configs.h"
#include "configs.h"

namespace cirsim {

std::unique_ptr<Config> InitialConfigs::Create0(const std::string& cfg_file_name) {
        std::unique_ptr<Config> cfg = std::make_unique<Config>(cfg_file_name);
        cfg->description_ = "0: initial config";

        std::size_t n_cells = 100;

        std::string lock_timer_id = "LockTimer";
        std::string cell_dim_id = "CellDim";
        std::string lock_cell_base_id = "LockCell";
        std::string starting_cell_id = Configs::CreateId(lock_cell_base_id, 0);
        std::string lock_grid_id = "LockGrid";
        std::string cell_atom_id = "CellAtom";
        std::string grid_atom_id = "GridAtom";
        std::string bin_grid_lock_start_id = "BinGridLockStart";
        std::string bin_grid_lock_end_id = "BinGridLockEnd";
        std::vector<std::string> cell_atom_ids{cell_atom_id};
        std::vector<std::string> grid_atom_ids{grid_atom_id};

        std::string bin_grid_lock_start_name = "GridLockStart";
        std::string bin_grid_lock_end_name = "GridLockEnd";

        std::size_t n_lock_cells_x = 30;
        std::size_t n_lock_cells_y = 30;
        std::size_t n_grid_bins_x = 15;
        std::size_t n_grid_bins_y = 15;

        std::string cell_inner_radius = "0.2";
        std::string cell_outer_radius = "0.5";
        std::string piston_len = "0.3";

        std::string atom_mass = "1.0";

        cfg->lock_timers_.reserve(1);
        std::vector<TimeSpan> cell_lock_spans{
                TimeSpan(0, 270)
        };
        std::vector<TimeSpan> grid_lock_spans{
                TimeSpan(270, 299)
        };
        cfg->lock_timers_.emplace_back(
                lock_timer_id, 300,
                cell_lock_spans, grid_lock_spans
        );

        cfg->cell_dims_.reserve(1);
        cfg->cell_dims_.emplace_back(cell_dim_id, n_cells);

        cfg->lock_cells_.reserve(n_cells);
        for (std::size_t cell_index = 0; cell_index < n_cells; ++cell_index) {
                std::string cell_id = Configs::CreateId(lock_cell_base_id, cell_index);
                cfg->lock_cells_.emplace_back(
                        cell_id, cell_index,
                        lock_timer_id, cell_dim_id, grid_atom_id,
                        cell_inner_radius,
                        cell_outer_radius,
                        piston_len);
        }

        cfg->lock_grids_.reserve(1);
        cfg->lock_grids_.emplace_back(
                lock_grid_id, lock_timer_id,
                n_lock_cells_x, n_lock_cells_y,
                Vec("-0.1", "-0.1"),
                Vec("0.1", "0.1"),
                "0.09"
        );

        cfg->cell_atoms_.reserve(1);
        cfg->cell_atoms_.emplace_back(
                cell_atom_id,
                atom_mass, starting_cell_id,
                "0.4", "0.01"
        );

        cfg->grid_atoms_.reserve(1);
        cfg->grid_atoms_.emplace_back(
                grid_atom_id, lock_grid_id,
                atom_mass,
                Vec("0.01", "0.01"),
                Vec("0.001", "0.001")
        );

        cfg->bin_grids_.reserve(2);
        cfg->bin_grids_.emplace_back(
                bin_grid_lock_start_id,
                bin_grid_lock_start_name,
                cell_atom_ids, grid_atom_ids,
                n_grid_bins_x, n_grid_bins_y,
                Vec("-0.1", "-0.1"),
                Vec("0.1", "0.1"),
                0L
        );
        cfg->bin_grids_.emplace_back(
                bin_grid_lock_end_id,
                bin_grid_lock_end_name,
                cell_atom_ids, grid_atom_ids,
                n_grid_bins_x, n_grid_bins_y,
                Vec("-0.1", "-0.1"),
                Vec("0.1", "0.1"),
                -1L
        );

        return cfg;
}

std::unique_ptr<Config> InitialConfigs::Create1(const std::string& cfg_file_name) {
        std::unique_ptr<Config> cfg = std::make_unique<Config>(cfg_file_name);
        cfg->description_ = "1: adjust timings";

        std::size_t n_cells = 100;

        std::string lock_timer_id = "LockTimer";
        std::string cell_dim_id = "CellDim";
        std::string lock_cell_base_id = "LockCell";
        std::string starting_cell_id = Configs::CreateId(lock_cell_base_id, 0);
        std::string lock_grid_id = "LockGrid";
        std::string cell_atom_id = "CellAtom";
        std::string grid_atom_id = "GridAtom";
        std::string bin_grid_lock_start_id = "BinGridLockStart";
        std::string bin_grid_lock_end_id = "BinGridLockEnd";
        std::vector<std::string> cell_atom_ids{cell_atom_id};
        std::vector<std::string> grid_atom_ids{grid_atom_id};

        std::string bin_grid_lock_start_name = "GridLockStart";
        std::string bin_grid_lock_end_name = "GridLockEnd";

        std::size_t n_lock_cells_x = 30;
        std::size_t n_lock_cells_y = 30;
        std::size_t n_grid_bins_x = 15;
        std::size_t n_grid_bins_y = 15;

        std::string cell_inner_radius = "0.2";
        std::string cell_outer_radius = "0.5";
        std::string piston_len = "0.3";

        std::string atom_mass = "1.0";

        cfg->lock_timers_.reserve(1);
        std::vector<TimeSpan> cell_lock_spans{
                TimeSpan(0, 100)
        };
        std::vector<TimeSpan> grid_lock_spans{
                TimeSpan(100, 999)
        };
        cfg->lock_timers_.emplace_back(
                lock_timer_id, 1000,
                cell_lock_spans, grid_lock_spans
        );

        cfg->cell_dims_.reserve(1);
        cfg->cell_dims_.emplace_back(cell_dim_id, n_cells);

        cfg->lock_cells_.reserve(n_cells);
        for (std::size_t cell_index = 0; cell_index < n_cells; ++cell_index) {
                std::string cell_id = Configs::CreateId(lock_cell_base_id, cell_index);
                cfg->lock_cells_.emplace_back(
                        cell_id, cell_index,
                        lock_timer_id, cell_dim_id, grid_atom_id,
                        cell_inner_radius,
                        cell_outer_radius,
                        piston_len);
        }

        cfg->lock_grids_.reserve(1);
        cfg->lock_grids_.emplace_back(
                lock_grid_id, lock_timer_id,
                n_lock_cells_x, n_lock_cells_y,
                Vec("-0.1", "-0.1"),
                Vec("0.1", "0.1"),
                "0.09"
        );

        cfg->cell_atoms_.reserve(1);
        cfg->cell_atoms_.emplace_back(
                cell_atom_id,
                atom_mass, starting_cell_id,
                "0.4", "0.01"
        );

        cfg->grid_atoms_.reserve(1);
        cfg->grid_atoms_.emplace_back(
                grid_atom_id, lock_grid_id,
                atom_mass,
                Vec("0.01", "0.01"),
                Vec("0.001", "0.001")
        );

        cfg->bin_grids_.reserve(2);
        cfg->bin_grids_.emplace_back(
                bin_grid_lock_start_id,
                bin_grid_lock_start_name,
                cell_atom_ids, grid_atom_ids,
                n_grid_bins_x, n_grid_bins_y,
                Vec("-0.1", "-0.1"),
                Vec("0.1", "0.1"),
                0L
        );
        cfg->bin_grids_.emplace_back(
                bin_grid_lock_end_id,
                bin_grid_lock_end_name,
                cell_atom_ids, grid_atom_ids,
                n_grid_bins_x, n_grid_bins_y,
                Vec("-0.1", "-0.1"),
                Vec("0.1", "0.1"),
                -1L
        );

        return cfg;
}

std::unique_ptr<Config> InitialConfigs::Create2(const std::string& cfg_file_name) {
        std::unique_ptr<Config> cfg = std::make_unique<Config>(cfg_file_name);
        cfg->description_ = "2: add relative plot and counting";

        std::size_t n_cells = 100;

        std::string lock_timer_id = "LockTimer";
        std::string cell_dim_id = "CellDim";
        std::string lock_cell_base_id = "LockCell";
        std::string starting_cell_id = Configs::CreateId(lock_cell_base_id, 0);
        std::string lock_grid_id = "LockGrid";
        std::string cell_atom_id = "CellAtom";
        std::string grid_atom_id = "GridAtom";
        std::string bin_grid_lock_relative_id = "BinGridLockRelative";
        std::string bin_grid_lock_start_id = "BinGridLockStart";
        std::string bin_grid_lock_end_id = "BinGridLockEnd";
        std::vector<std::string> cell_atom_ids{cell_atom_id};
        std::vector<std::string> grid_atom_ids{grid_atom_id};

        std::string bin_grid_lock_relative_name = "GridLockRelative";
        std::string bin_grid_lock_start_name = "GridLockStart";
        std::string bin_grid_lock_end_name = "GridLockEnd";

        std::size_t n_lock_cells_x = 30;
        std::size_t n_lock_cells_y = 30;
        std::size_t n_grid_bins_x = 15;
        std::size_t n_grid_bins_y = 15;

        std::string cell_inner_radius = "0.2";
        std::string cell_outer_radius = "0.5";
        std::string piston_len = "0.3";

        std::string atom_mass = "1.0";

        cfg->lock_timers_.reserve(1);
        std::vector<TimeSpan> cell_lock_spans{
                TimeSpan(0, 100)
        };
        std::vector<TimeSpan> grid_lock_spans{
                TimeSpan(100, 999)
        };
        cfg->lock_timers_.emplace_back(
                lock_timer_id, 1000,
                cell_lock_spans, grid_lock_spans
        );

        cfg->cell_dims_.reserve(1);
        cfg->cell_dims_.emplace_back(cell_dim_id, n_cells);

        cfg->lock_cells_.reserve(n_cells);
        for (std::size_t cell_index = 0; cell_index < n_cells; ++cell_index) {
                std::string cell_id = Configs::CreateId(lock_cell_base_id, cell_index);
                cfg->lock_cells_.emplace_back(
                        cell_id, cell_index,
                        lock_timer_id, cell_dim_id, grid_atom_id,
                        cell_inner_radius,
                        cell_outer_radius,
                        piston_len);
        }

        cfg->lock_grids_.reserve(1);
        cfg->lock_grids_.emplace_back(
                lock_grid_id, lock_timer_id,
                n_lock_cells_x, n_lock_cells_y,
                Vec("-0.1", "-0.1"),
                Vec("0.1", "0.1"),
                "0.09"
        );

        cfg->cell_atoms_.reserve(1);
        cfg->cell_atoms_.emplace_back(
                cell_atom_id,
                atom_mass, starting_cell_id,
                "0.4", "0.01"
        );

        cfg->grid_atoms_.reserve(1);
        cfg->grid_atoms_.emplace_back(
                grid_atom_id, lock_grid_id,
                atom_mass,
                Vec("0.01", "0.01"),
                Vec("0.001", "0.001")
        );

        cfg->bin_grids_.reserve(3);

        cfg->bin_grids_.emplace_back(
                bin_grid_lock_relative_id,
                bin_grid_lock_relative_name,
                cell_atom_ids, grid_atom_ids,
                n_grid_bins_x, n_grid_bins_y,
                Vec("-0.1", "-0.1"),
                Vec("0.1", "0.1"),
                std::vector{0L, -1L},
                RelCountType::LOG_RATIO
        );

        cfg->bin_grids_.emplace_back(
                bin_grid_lock_start_id,
                bin_grid_lock_start_name,
                cell_atom_ids, grid_atom_ids,
                n_grid_bins_x, n_grid_bins_y,
                Vec("-0.1", "-0.1"),
                Vec("0.1", "0.1"),
                0L
        );
        cfg->bin_grids_.emplace_back(
                bin_grid_lock_end_id,
                bin_grid_lock_end_name,
                cell_atom_ids, grid_atom_ids,
                n_grid_bins_x, n_grid_bins_y,
                Vec("-0.1", "-0.1"),
                Vec("0.1", "0.1"),
                -1L
        );

        return cfg;
}

} // namespace cirsim
