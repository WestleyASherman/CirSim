//
// Created by wsherman on 2/24/24.
//

#ifndef CIRSIM_COL_CELL_ATOM_PISTON_H
#define CIRSIM_COL_CELL_ATOM_PISTON_H

#include "col_next.h"
#include "../atom.h"
#include "../cell_atom.h"
#include "../lock_cell.h"

namespace cirsim {

class ColCellAtomPiston : public ColNext {
public:
    explicit ColCellAtomPiston(mpf_class next_collision_time, CellAtom& cell_atom,
                               LockCell& lock_cell);

    ~ColCellAtomPiston() override;

    [[nodiscard]] std::string ColName() const override;

    [[nodiscard]] std::string ColDetails() const override;

    void Apply(const ColApplyEnv& env) override;

protected:
    CellAtom& cell_atom_;
    LockCell& lock_cell_;
};

} // namespace cirsim

#endif //CIRSIM_COL_CELL_ATOM_PISTON_H
