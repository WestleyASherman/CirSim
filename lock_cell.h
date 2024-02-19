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

namespace cirsim {

class SimCounter;

class LockCell : public Cell {
public:
    explicit LockCell(const LockCellCfg &cfg, std::size_t cell_index,
                      const CellDim &cell_dim, const GridAtom &grid_atom);

    ~LockCell() override;

    [[nodiscard]] mpf_class GetPistonPos() const;

    [[nodiscard]] mpf_class GetPistonVel() const;

    [[nodiscard]] Vec GetPistonTop() const;

    [[nodiscard]] Vec GetPistonInnerEnd() const;

    [[nodiscard]] Vec GetPistonOuterEnd() const;

    [[nodiscard]] Vec GetAtomPoint(const mpf_class &atom_pos) const;

protected:
    const LockCellCfg &lock_cell_cfg_;
    const GridAtom &grid_atom_;

public:
    const Vec rev_inner_point_;
    const Vec rev_outer_point_;
    const Vec fwd_inner_point_;
    const Vec fwd_outer_point_;
    const Vec cen_inner_point_;
    const Vec cen_outer_point_;
    const mpf_class piston_len_;
    const Vec piston_dir_;
    const Vec piston_rod_;
};

} // namespace cirsim

#endif //CIRSIM_LOCK_CELL_H
