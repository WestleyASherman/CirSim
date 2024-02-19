//
// Created by wsherman on 1/20/24.
//

#include "simulation.h"

#include <iomanip>
#include <sstream>
#include <iostream>

#include "usr_msg_error.h"
#include "mpf_util.h"
#include "configs.h"

namespace cirsim {

Simulation::Simulation(const std::string &cfg_file_name, int config_id)
        : cfg_(Configs::Create(cfg_file_name, config_id)),
        // iteration
          iteration_(0L),
        // randomness
          random_seed_(cfg_->random_seed_),
          random_engine_(random_seed_),
        // lock timers
          lock_timers_(),
        // cells and grid
          cell_dims_(),
          lock_cells_(),
          lock_grids_(),
        // atoms
          cell_atoms_(),
          grid_atoms_(),
        // composition
          mover_(*this),
          counter_(*this),
          texter_(*this),
        // constants
          neg_one_("-1.0"),
          zero_("0.0"),
          half_("0.5"),
          one_("1.0"),
          two_("2.0"),
        // simulation params
          time_step_(cfg_->time_step_),
          vel_dist_(0.0L, 1.0L),
        // energy
          total_energy_(neg_one_) {
    CreateLockTimers();
    EntitiesById<LockTimer> lock_timers_by_id(lock_timers_);

    CreateCellDims();
    EntitiesById<CellDim> cell_dims_by_id(cell_dims_);

    CreateGridAtoms();
    EntitiesById<GridAtom> grid_atoms_by_id(grid_atoms_);

    CreateLockCells(cell_dims_by_id, grid_atoms_by_id);
    EntitiesById<LockCell> lock_cells_by_id(lock_cells_);

    CreateLockGrids();
    EntitiesById<LockGrid> lock_grids_by_id(lock_grids_);

    CreateCellAtoms();
    EntitiesById<CellAtom> cell_atoms_by_id(cell_atoms_);


}

Simulation::~Simulation()
= default;

std::string Simulation::GetDescription() const {
    return cfg_->description_;
}

std::size_t Simulation::GetTotalIterations() const {
    return cfg_->total_iterations_;
}

std::size_t Simulation::GetIterationsPerOutputRow() const {
    return cfg_->iterations_per_output_row_;
}

mpf_class Simulation::total_energy() {
    if (total_energy_ < zero_) {
        total_energy_ = zero_;
        /*
        for (Atom *atom: all_atoms_) {
            total_energy_ += atom->kin();
        }*/
    }
    return total_energy_;
}

void Simulation::DoTimeStep() {
    total_energy_ = neg_one_;

    mpf_class time_remaining = time_step_;
    while (time_remaining > zero_) {
        mover_.FindAndApplyNextCollision(time_remaining);
    }

    counter_.CountTimeStep();
}

std::string Simulation::Text() const {
    return texter_.Text();
}

std::string Simulation::OutputHeader() {
    return "#iteration\ttotal_energy";
}

std::string Simulation::OutputRow() {
    std::stringstream ss;
    ss << iteration_
       << '\t' << std::setprecision(16) << total_energy();
    return ss.str();
}

void Simulation::CreateLockTimers() {
    lock_timers_.reserve(cfg_->lock_timers_.size());
    for (const LockTimerCfg &lock_timer_cfg: cfg_->lock_timers_) {
        lock_timers_.emplace_back(lock_timer_cfg);
    }
}

void Simulation::CreateCellDims() {
    cell_dims_.reserve(cfg_->cell_dims_.size());
    for (const CellDimCfg &cell_dim_cfg: cfg_->cell_dims_) {
        cell_dims_.emplace_back(cell_dim_cfg);
    }
}

void Simulation::CreateLockCells(EntitiesById<CellDim> &cell_dims_by_id,
                                 EntitiesById<GridAtom> &grid_atoms_by_id) {
    const std::size_t n_lock_cells = cfg_->lock_cells_.size();
    lock_cells_.reserve(n_lock_cells);
    for (std::size_t cell_index = 0; cell_index < n_lock_cells; ++cell_index) {
        const LockCellCfg &cfg = cfg_->lock_cells_[cell_index];
        const CellDim *cell_dim = cell_dims_by_id.Get(
                cfg.cell_dim_id_, cfg.id_, "CellDim"
        );
        const GridAtom *grid_atom = grid_atoms_by_id.Get(
                cfg.grid_atom_id_, cfg.id_, "GridAtom"
        );
        lock_cells_.emplace_back(cfg, cell_index, *cell_dim, *grid_atom);
    }
}

void Simulation::CreateLockGrids() {
    lock_grids_.reserve(cfg_->lock_grids_.size());
    for (const LockGridCfg &lock_grid_cfg: cfg_->lock_grids_) {
        lock_grids_.emplace_back(lock_grid_cfg);
    }
}

void Simulation::CreateCellAtoms() {
    cell_atoms_.reserve(cfg_->cell_atoms_.size());
    for (const CellAtomCfg &cell_atom_cfg: cfg_->cell_atoms_) {
        cell_atoms_.emplace_back(cell_atom_cfg);
    }
}

void Simulation::CreateGridAtoms() {
    grid_atoms_.reserve(cfg_->grid_atoms_.size());
    for (const GridAtomCfg &grid_atom_cfg: cfg_->grid_atoms_) {
        grid_atoms_.emplace_back(grid_atom_cfg);
    }
}

} // namespace cirsim
