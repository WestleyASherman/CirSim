//
// Created by wsherman on 3/2/24.
//

#include "mov_grid_atom_y.h"

#include "../simulation.h"
#include "../col/col_grid_atom_y.h"
#include "../mpf_const.h"

namespace cirsim {

MovGridAtomY::MovGridAtomY(Simulation &sim)
        : MovFinder(sim) {
}

MovGridAtomY::~MovGridAtomY()
= default;

std::string MovGridAtomY::FinderName() const {
    return "MovGridAtomY";
}

void MovGridAtomY::NextCollision(std::unique_ptr<ColNext> &col) {
    const mpf_class &zero = MpfConst::zero();

    // grid atom against cell walls

    for (GridAtom &grid_atom: sim_.grid_atoms_) {
        LockGridCell &grid_cell = *(grid_atom.grid_cell_);

        const mpf_class &vel = grid_atom.vel_.y();
        if (vel != zero) {
            const mpf_class &wall_pos = vel < zero
                                        ? grid_cell.cell_min_.y()
                                        : grid_cell.cell_max_.y();
            const mpf_class time((wall_pos - grid_atom.pos_.y()) / vel);
            if (time < col->next_collision_time_) {
                col = std::make_unique<ColGridAtomY>(
                        std::max(time, zero),
                        grid_atom
                );
            }
        }
    }
}

} // namespace cirsim
