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
#include "mpf_const.h"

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
        // simulation params
          time_step_(cfg_->time_step_),
          vel_dist_(0.0L, 1.0L),
        // energy
          total_energy_(MpfConst::neg_one()) {
    CreateLockTimers();
    EntitiesById<LockTimer> lock_timers_by_id(lock_timers_);

    CreateCellDims();
    EntitiesById<CellDim> cell_dims_by_id(cell_dims_);

    CreateLockGrids(lock_timers_by_id);
    EntitiesById<LockGrid> lock_grids_by_id(lock_grids_);

    CreateGridAtoms(lock_grids_by_id);
    EntitiesById<GridAtom> grid_atoms_by_id(grid_atoms_);

    CreateLockCells(lock_timers_by_id, cell_dims_by_id, grid_atoms_by_id);
    EntitiesById<LockCell> lock_cells_by_id(lock_cells_);

    CreateCellAtoms(lock_cells_by_id);
    EntitiesById<CellAtom> cell_atoms_by_id(cell_atoms_);

    CreateAllAtoms();

    CreateBinGrids(cell_atoms_by_id, grid_atoms_by_id);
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
    if (total_energy_ < MpfConst::zero()) {
        total_energy_ = MpfConst::zero();
        for (Atom *atom: all_atoms_) {
            total_energy_ += atom->CalcKinEnergy();
        }
    }
    return total_energy_;
}

void Simulation::DoTimeStep() {
    total_energy_ = MpfConst::neg_one();

    const mpf_class &zero = MpfConst::zero();
    mpf_class time_remaining = time_step_;
    while (time_remaining > zero) {
        mover_.FindAndApplyNextCollision(time_remaining);
    }

    counter_.CountTimeStep();
    ++iteration_;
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
        lock_timers_.emplace_back(lock_timer_cfg, iteration_);
    }
}

void Simulation::CreateCellDims() {
    cell_dims_.reserve(cfg_->cell_dims_.size());
    for (const CellDimCfg &cell_dim_cfg: cfg_->cell_dims_) {
        cell_dims_.emplace_back(cell_dim_cfg);
    }
}

void Simulation::CreateLockCells(EntitiesById<LockTimer> lock_timers_by_id,
                                 EntitiesById<CellDim> &cell_dims_by_id,
                                 EntitiesById<GridAtom> &grid_atoms_by_id) {
    const std::size_t n_lock_cells = cfg_->lock_cells_.size();
    lock_cells_.reserve(n_lock_cells);
    for (std::size_t cell_index = 0; cell_index < n_lock_cells; ++cell_index) {
        const LockCellCfg &cfg = cfg_->lock_cells_[cell_index];
        const LockTimer *lock_timer = lock_timers_by_id.Get(
                cfg.lock_timer_id_, cfg.id_, "LockTimer"
        );
        const CellDim *cell_dim = cell_dims_by_id.Get(
                cfg.cell_dim_id_, cfg.id_, "CellDim"
        );
        GridAtom *grid_atom = grid_atoms_by_id.Get(
                cfg.grid_atom_id_, cfg.id_, "GridAtom"
        );
        lock_cells_.emplace_back(cfg, *lock_timer, *cell_dim, *grid_atom, cell_index);
    }
}

void Simulation::CreateLockGrids(EntitiesById<LockTimer> lock_timers_by_id) {
    lock_grids_.reserve(cfg_->lock_grids_.size());
    for (const LockGridCfg &lock_grid_cfg: cfg_->lock_grids_) {
        const LockTimer *lock_timer = lock_timers_by_id.Get(
                lock_grid_cfg.lock_timer_id_,
                lock_grid_cfg.id_, "LockTimer"
        );
        lock_grids_.emplace_back(lock_grid_cfg, *lock_timer);
    }
    for (LockGrid &lock_grid: lock_grids_) {
        for (LockGridCell &grid_cell: lock_grid.all_cells_) {
            grid_cell.parent_grid_ = &lock_grid;
        }
    }
}

void Simulation::CreateCellAtoms(EntitiesById<LockCell> lock_cells_by_id) {
    cell_atoms_.reserve(cfg_->cell_atoms_.size());
    for (const CellAtomCfg &cell_atom_cfg: cfg_->cell_atoms_) {
        const std::string &lock_cell_id = cell_atom_cfg.starting_cell_id_;
        LockCell *lock_cell = lock_cells_by_id.Get(
                lock_cell_id, cell_atom_cfg.id_, "LockCell"
        );
        cell_atoms_.emplace_back(cell_atom_cfg, lock_cell);
    }
}

void Simulation::CreateGridAtoms(EntitiesById<LockGrid> lock_grids_by_id) {
    grid_atoms_.reserve(cfg_->grid_atoms_.size());
    for (const GridAtomCfg &grid_atom_cfg: cfg_->grid_atoms_) {
        const std::string &lock_grid_id = grid_atom_cfg.lock_grid_id_;
        LockGrid *lock_grid = lock_grids_by_id.Get(
                lock_grid_id, grid_atom_cfg.id_, "LockGrid"
        );
        grid_atoms_.emplace_back(grid_atom_cfg, lock_grid);
    }
}

void Simulation::CreateAllAtoms() {
    std::size_t n_all_atoms =
            cell_atoms_.size() +
            grid_atoms_.size();
    all_atoms_.reserve(n_all_atoms);
    for (CellAtom &cell_atom: cell_atoms_) {
        all_atoms_.push_back(&cell_atom);
    }
    for (GridAtom &grid_atom: grid_atoms_) {
        all_atoms_.push_back(&grid_atom);
    }
}

void Simulation::CreateBinGrids(EntitiesById<CellAtom> &cell_atoms_by_id,
                                EntitiesById<GridAtom> &grid_atoms_by_id) {
    bin_grids_.reserve(cfg_->bin_grids_.size());
    for (const BinGridCfg &bin_grid_cfg: cfg_->bin_grids_) {

        const std::vector<std::string> &cell_atom_ids = bin_grid_cfg.cell_atom_ids_;
        std::vector<CellAtom *> cell_atoms;
        cell_atoms.reserve(cell_atom_ids.size());
        for (const std::string &cell_atom_id: cell_atom_ids) {
            CellAtom *cell_atom = cell_atoms_by_id.Get(
                    cell_atom_id, bin_grid_cfg.id_, "CellAtom"
            );
            cell_atoms.emplace_back(cell_atom);
        }

        const std::vector<std::string> &grid_atom_ids = bin_grid_cfg.grid_atom_ids_;
        std::vector<GridAtom *> grid_atoms;
        grid_atoms.reserve(grid_atom_ids.size());
        for (const std::string &grid_atom_id: grid_atom_ids) {
            GridAtom *grid_atom = grid_atoms_by_id.Get(
                    grid_atom_id, bin_grid_cfg.id_, "GridAtom"
            );
            grid_atoms.emplace_back(grid_atom);
        }

        bin_grids_.emplace_back(bin_grid_cfg, cell_atoms, grid_atoms);
    }
}

} // namespace cirsim
