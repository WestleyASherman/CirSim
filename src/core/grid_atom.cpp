//
// Created by wsherman on 1/28/24.
//

#include "grid_atom.h"
#include "usr_msg_error.h"
#include "mpf_const.h"

namespace cirsim {

GridAtom::GridAtom(const GridAtomCfg &cfg, LockGrid *lock_grid)
        : Atom(cfg),
          grid_atom_cfg_(cfg),
          mass_(cfg.mass_),
          grid_cell_(FindGridCell(lock_grid, cfg.pos_)),
          pos_(cfg.pos_),
          vel_(cfg.vel_) {
}

GridAtom::~GridAtom()
= default;

mpf_class GridAtom::CalcKinEnergy() const {
    return MpfConst::half() * mass_ * vel_.lenSq();
}

void GridAtom::MovePosByTime(const mpf_class &time_increment) {
    pos_ = Vec::Add(pos_, Vec::Scale(time_increment, vel_));
}

LockGridCell *GridAtom::FindGridCell(LockGrid *lock_grid, const Vec &pos) {
    LockGridCell *found_cell = nullptr;
    for (LockGridCell &cell: lock_grid->all_cells_) {
        if (cell.is_open_
            && cell.cell_min_.x() <= pos.x() && pos.x() <= cell.cell_max_.x()
            && cell.cell_min_.y() <= pos.y() && pos.y() <= cell.cell_max_.y()) {
            found_cell = &cell;
            break;
        }
    }
    if (found_cell == nullptr) {
        std::string msg = "Unable to find grid cell (" + lock_grid->GetId() + ")";
        throw UsrMsgError(msg);
    }
    return found_cell;
}

} // namespace cirsim
