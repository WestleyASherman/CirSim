//
// Created by wsherman on 1/21/24.
//

#include "lock_cell.h"

namespace cirsim {

LockCell::LockCell(const LockCellCfg &cfg, std::size_t cell_index,
                   const CellDim &cell_dim, const GridAtom &grid_atom)
        : Cell(cfg),
          lock_cell_cfg_(cfg),
          grid_atom_(grid_atom),
          rev_inner_point_(cell_dim.GetRevPoint(cell_index, cfg.inner_radius_)),
          rev_outer_point_(cell_dim.GetRevPoint(cell_index, cfg.outer_radius_)),
          fwd_inner_point_(cell_dim.GetFwdPoint(cell_index, cfg.inner_radius_)),
          fwd_outer_point_(cell_dim.GetFwdPoint(cell_index, cfg.outer_radius_)),
          cen_inner_point_(Vec::Midpoint(rev_inner_point_, fwd_inner_point_)),
          cen_outer_point_(Vec::Midpoint(rev_outer_point_, fwd_outer_point_)),
          piston_len_(cfg.piston_len_),
          piston_dir_(cell_dim.GetPistonDir(cell_index)),
          piston_rod_(cell_dim.GetPistonRod(cell_index, cfg.piston_len_)) {
}

LockCell::~LockCell()
= default;

mpf_class LockCell::GetPistonPos() const {
    mpf_class pos_dif = Vec::Dot(piston_dir_, grid_atom_.pos_);
    return pos_dif + piston_len_;
}

mpf_class LockCell::GetPistonVel() const {
    return Vec::Dot(piston_dir_, grid_atom_.vel_);
}

Vec LockCell::GetPistonTop() const {
    mpf_class piston_pos = GetPistonPos();
    return Vec::Scale(piston_pos, piston_dir_);
}

Vec LockCell::GetPistonInnerEnd() const {
    return grid_atom_.pos_;
}

Vec LockCell::GetPistonOuterEnd() const {
    return Vec::Add(grid_atom_.pos_, piston_rod_);
}

Vec LockCell::GetAtomPoint(const mpf_class &atom_pos) const {
    return Vec::Scale(atom_pos, piston_dir_);
}

} // namespace cirsim
