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
        const std::size_t cell_index = cell_atom.cell_index_;
        const LockCell &lock_cell = sim_.lock_cells_[cell_index];

        const mpf_class &vel = cell_atom.vel_;
        if (vel > zero) {
            const mpf_class time((lock_cell.outer_radius_ - cell_atom.pos_) / vel);
            if (time < col->next_collision_time_) {
                std::size_t cell_index_beyond = (cell_index + 1) % sim_.lock_cells_.size();
                col = std::make_unique<ColGasBeyondMax>(
                        std::max(time, zero),
                        lock_cell, cell_atom, cell_index_beyond
                );
            }
        }
    }

}

} // namespace cirsim
