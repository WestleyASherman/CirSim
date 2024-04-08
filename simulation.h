//
// Created by wsherman on 1/20/24.
//

#ifndef CIRSIM_SIMULATION_H
#define CIRSIM_SIMULATION_H

#include <gmpxx.h>

#include <memory>
#include <string>
#include <random>

#include "config.h"
#include "sim_mover.h"
#include "sim_counter.h"
#include "sim_texter.h"
#include "cell_dim.h"
#include "lock_timer.h"
#include "lock_cell.h"
#include "lock_grid.h"
#include "cell_atom.h"
#include "grid_atom.h"
#include "entities_by_id.h"
#include "bin_grid.h"

namespace cirsim {

class Simulation {
public:
    explicit Simulation(const std::string &cfg_file_name, int config_id);

    virtual ~Simulation();

    // config

    [[nodiscard]] std::string GetDescription() const;

    [[nodiscard]] std::size_t GetTotalIterations() const;

    [[nodiscard]] std::size_t GetIterationsPerOutputRow() const;

    // energy

    [[nodiscard]] mpf_class total_energy();

    // simulation dynamics

    void DoTimeStep();

    // text

    [[nodiscard]] std::string Text() const;

    // output

    static std::string OutputHeader();

    std::string OutputRow();

    // Config (simulation entities have references to this local copy)
    const std::unique_ptr<Config> cfg_;
    // iteration
    std::size_t iteration_;
    // randomness
    unsigned long random_seed_;
    std::default_random_engine random_engine_;
    // lock timers
    std::vector<LockTimer> lock_timers_;
    // cells and grid
    std::vector<CellDim> cell_dims_;
    std::vector<LockCell> lock_cells_;
    std::vector<LockGrid> lock_grids_;
    // atoms
    std::vector<CellAtom> cell_atoms_;
    std::vector<GridAtom> grid_atoms_;
    std::vector<Atom *> all_atoms_;
    // counting bins
    std::vector<BinGrid> bin_grids_;
    // composition
    const SimMover mover_;
    const SimCounter counter_;
    const SimTexter texter_;

protected:
    void CreateLockTimers();

    void CreateCellDims();

    void CreateLockCells(EntitiesById<LockTimer> lock_timers_by_id,
                         EntitiesById<CellDim> &cell_dims_by_id,
                         EntitiesById<GridAtom> &grid_atoms_by_id);

    void CreateLockGrids(EntitiesById<LockTimer> lock_timers_by_id);

    void CreateCellAtoms(EntitiesById<LockCell> lock_cells_by_id);

    void CreateGridAtoms(EntitiesById<LockGrid> lock_grids_by_id);

    void CreateAllAtoms();

    void CreateBinGrids(EntitiesById<CellAtom> &cell_atoms_by_id,
                        EntitiesById<GridAtom> &grid_atoms_by_id);

    // simulation params
    mpf_class time_step_;
    std::normal_distribution<long double> vel_dist_;
    // energy
    mpf_class total_energy_;

};

} // namespace cirsim

#endif //CIRSIM_SIMULATION_H
