//
// Created by wsherman on 1/20/24.
//

#include "sim_mover.h"

#include <iostream>

#include "simulation.h"
#include "col/col_none.h"
#include "mov/mov_beyond_wall.h"
#include "mov/mov_cell_atom_piston.h"
#include "mov/mov_grid_atom_x.h"
#include "mov/mov_grid_atom_y.h"
#include "mpf_const.h"

namespace cirsim {

SimMover::SimMover(Simulation &sim)
        : sim_(sim),
          mov_finders_(CreateMovFinders(sim)),
          col_apply_env_(sim_.counter_) {
}

SimMover::~SimMover()
= default;

void SimMover::FindAndApplyNextCollision(mpf_class &step_time_remaining) const {
    std::unique_ptr<ColNext> col = std::make_unique<ColNone>(step_time_remaining);

    for (const std::unique_ptr<MovFinder> &mov_finder: mov_finders_) {
        // std::cout << "mov_finder: " << mov_finder->FinderName() << ": begin" << std::endl;
        mov_finder->NextCollision(col);
        // std::cout << "mov_finder: " << mov_finder->FinderName() << ": end" << std::endl;
    }

    if (col->next_collision_time_ < step_time_remaining) {
        //std::cout << "collision <= remaining: "
        //          << col->next_collision_time_ << " "
        //          << step_time_remaining << " "
        //          << col->ColName() << " "
        //          << col->ColDetails()
        //          << std::endl;
        MovePositionsByTimeIncrement(col->next_collision_time_);
        step_time_remaining -= col->next_collision_time_;
    } else {
        MovePositionsByTimeIncrement(step_time_remaining);
        step_time_remaining = MpfConst::zero();
    }

    col->Apply(col_apply_env_);
}

void SimMover::MovePositionsByTimeIncrement(const mpf_class &time_increment) const {
    for (CellAtom &cell_atom: sim_.cell_atoms_) {
        cell_atom.MovePosByTime(time_increment);
    }
    for (GridAtom &grid_atom: sim_.grid_atoms_) {
        grid_atom.MovePosByTime(time_increment);
    }
}

std::vector<std::unique_ptr<MovFinder>> SimMover::CreateMovFinders(Simulation &sim) {
    std::vector<std::unique_ptr<MovFinder>> mov_finders;
    mov_finders.reserve(1);

    mov_finders.push_back(std::make_unique<MovBeyondWall>(sim));
    mov_finders.push_back(std::make_unique<MovCellAtomPiston>(sim));
    mov_finders.push_back(std::make_unique<MovGridAtomX>(sim));
    mov_finders.push_back(std::make_unique<MovGridAtomY>(sim));

    return mov_finders;
}

} // namespace cirsim
