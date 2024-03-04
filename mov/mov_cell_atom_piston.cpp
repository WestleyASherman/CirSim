//
// Created by wsherman on 2/24/24.
//

#include "mov_cell_atom_piston.h"

#include "../simulation.h"
#include "../col/col_cell_atom_piston.h"
#include "../mpf_const.h"

namespace cirsim {

MovCellAtomPiston::MovCellAtomPiston(Simulation &sim)
        : MovFinder(sim) {
}

MovCellAtomPiston::~MovCellAtomPiston()
= default;

std::string MovCellAtomPiston::FinderName() const {
    return "MovCellAtomPiston";
}

void MovCellAtomPiston::NextCollision(std::unique_ptr<ColNext> &col) {
    const mpf_class &zero = MpfConst::zero();

    // cell atoms with grid atom

    for (CellAtom &cell_atom: sim_.cell_atoms_) {
        const std::size_t cell_index = cell_atom.cell_index_;
        LockCell &lock_cell = sim_.lock_cells_[cell_index];

        const mpf_class vel_dif = lock_cell.GetPistonVel() - cell_atom.vel_;
        if (vel_dif > zero) {
            const mpf_class pos_dif = cell_atom.pos_ - lock_cell.GetPistonPos();
            const mpf_class time(pos_dif / vel_dif);
            if (time < col->next_collision_time_) {
                std::size_t cell_index_beyond = (cell_index + 1) % sim_.lock_cells_.size();
                col = std::make_unique<ColCellAtomPiston>(
                        std::max(time, zero),
                        cell_atom, lock_cell
                );
            }
        }
    }
}

} // namespace cirsim
