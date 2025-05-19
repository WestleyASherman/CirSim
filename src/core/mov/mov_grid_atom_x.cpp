//
// Created by wsherman on 2/25/24.
//

#include "mov_grid_atom_x.h"

#include "../simulation.h"
#include "../col/col_grid_atom_x.h"
#include "../mpf_const.h"

namespace cirsim {

MovGridAtomX::MovGridAtomX(Simulation &sim)
        : MovFinder(sim) {
}

MovGridAtomX::~MovGridAtomX()
= default;

std::string MovGridAtomX::FinderName() const {
    return "MovGridAtomX";
}

void MovGridAtomX::NextCollision(std::unique_ptr<ColNext> &col) {
    const mpf_class &zero = MpfConst::zero();

    // grid atom against cell walls

    for (GridAtom &grid_atom: sim_.grid_atoms_) {
        LockGridCell &grid_cell = *(grid_atom.grid_cell_);

        const mpf_class &vel = grid_atom.vel_.x();
        if (vel != zero) {
            const mpf_class &wall_pos = vel < zero
                                        ? grid_cell.cell_min_.x()
                                        : grid_cell.cell_max_.x();
            const mpf_class time((wall_pos - grid_atom.pos_.x()) / vel);
            if (time < col->next_collision_time_) {
                col = std::make_unique<ColGridAtomX>(
                        std::max(time, zero),
                        grid_atom
                );
            }
        }
    }
}

} // namespace cirsim
