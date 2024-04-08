//
// Created by wsherman on 2/19/24.
//

#include "mov_beyond_wall.h"

#include "../simulation.h"
#include "../col/col_beyond_max.h"
#include "../mpf_const.h"

namespace cirsim {

MovBeyondWall::MovBeyondWall(Simulation &sim)
        : MovFinder(sim) {
}

MovBeyondWall::~MovBeyondWall()
= default;

std::string MovBeyondWall::FinderName() const {
    return "MovBeyondWall";
}

void MovBeyondWall::NextCollision(std::unique_ptr<ColNext> &col) {
    const mpf_class &zero = MpfConst::zero();

    // cell atoms beyond wall (max)

    for (CellAtom &cell_atom: sim_.cell_atoms_) {
        const LockCell &lock_cell = *(cell_atom.lock_cell_);

        const mpf_class &vel = cell_atom.vel_;
        if (vel > zero) {
            const mpf_class time((lock_cell.outer_radius_ - cell_atom.pos_) / vel);
            if (time < col->next_collision_time_) {
                std::size_t n_lock_cells = sim_.lock_cells_.size();
                std::size_t cell_index_beyond = (lock_cell.cell_index_ + 1) % n_lock_cells;
                LockCell *lock_cell_beyond = &(sim_.lock_cells_[cell_index_beyond]);
                col = std::make_unique<ColGasBeyondMax>(
                        std::max(time, zero),
                        lock_cell, cell_atom, lock_cell_beyond
                );
            }
        }
    }

}

} // namespace cirsim
