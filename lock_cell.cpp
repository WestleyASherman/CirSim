//
// Created by wsherman on 1/21/24.
//

#include "lock_cell.h"

namespace cirsim {

LockCell::LockCell(const LockCellCfg &cfg, const LockTimer &lock_timer,
                   std::size_t cell_index, const CellDim &cell_dim,
                   GridAtom &grid_atom)
        : Cell(cfg),
          lock_cell_cfg_(cfg),
          lock_timer_(lock_timer),
          grid_atom_(grid_atom),
          inner_radius_(cfg.inner_radius_),
          outer_radius_(cfg.outer_radius_),
          piston_len_(cfg.piston_len_),
          rev_inner_vertex_(cell_dim.GetRevVertex(cell_index, inner_radius_)),
          rev_outer_vertex_(cell_dim.GetRevVertex(cell_index, outer_radius_)),
          fwd_inner_vertex_(cell_dim.GetFwdVertex(cell_index, inner_radius_)),
          fwd_outer_vertex_(cell_dim.GetFwdVertex(cell_index, outer_radius_)),
          cell_inner_midpoint_(cell_dim.GetCellMidpoint(cell_index, inner_radius_)),
          cell_outer_midpoint_(cell_dim.GetCellMidpoint(cell_index, outer_radius_)),
          piston_dir_(cell_dim.GetPistonDir(cell_index)),
          piston_rod_(cell_dim.GetPistonRod(cell_index, piston_len_)) {
}

LockCell::~LockCell()
= default;

[[nodiscard]] bool LockCell::IsCellLocked() const {
    return lock_timer_.IsCellLocked();
}

[[nodiscard]] const mpf_class &LockCell::GetPistonMass() const {
    return grid_atom_.mass_;
}

mpf_class LockCell::GetPistonPos() const {
    mpf_class pos_dif = Vec::Dot(piston_dir_, grid_atom_.pos_);
    return pos_dif + piston_len_;
}

void LockCell::SetPistonVel(const mpf_class &vel) {
    const mpf_class increment = vel - Vec::Dot(piston_dir_, grid_atom_.vel_);
    grid_atom_.vel_ = Vec::Scale(increment, piston_dir_);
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
