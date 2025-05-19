//
// Created by wsherman on 1/21/24.
//

#ifndef CIRSIM_LOCK_CELL_H
#define CIRSIM_LOCK_CELL_H

#include "lock_cell_cfg.h"
#include "cell.h"

#include "vec_dbl.h"
#include "cell_dim.h"
#include "grid_atom.h"
#include "mtx.h"

namespace cirsim {

class SimCounter;

class LockCell : public Cell {
public:
    explicit LockCell(const LockCellCfg &cfg, const LockTimer &lock_timer,
                      const CellDim &cell_dim, GridAtom &grid_atom,
                      std::size_t cell_index);

    ~LockCell() override;

    [[nodiscard]] bool IsCellLocked() const;

    [[nodiscard]] const mpf_class &GetPistonMass() const;

    [[nodiscard]] mpf_class GetPistonPos() const;

    void SetPistonVel(const mpf_class &vel);

    [[nodiscard]] mpf_class GetPistonVel() const;

    [[nodiscard]] Vec GetPistonTop() const;

    [[nodiscard]] Vec GetPistonInnerEnd() const;

    [[nodiscard]] Vec GetPistonOuterEnd() const;

    [[nodiscard]] Vec GetAtomPoint(const mpf_class &atom_pos) const;

protected:
    const LockCellCfg &lock_cell_cfg_;
    const LockTimer &lock_timer_;
    GridAtom &grid_atom_;

public:
    const std::size_t cell_index_;
    const mpf_class inner_radius_;
    const mpf_class outer_radius_;
    const mpf_class piston_len_;
    const Vec rev_inner_vertex_;
    const Vec rev_outer_vertex_;
    const Vec fwd_inner_vertex_;
    const Vec fwd_outer_vertex_;
    const Vec cell_inner_midpoint_;
    const Vec cell_outer_midpoint_;
    const Vec piston_dir_;
    const Mtx piston_rot_;
    const Vec piston_rod_;
};

} // namespace cirsim

#endif //CIRSIM_LOCK_CELL_H
