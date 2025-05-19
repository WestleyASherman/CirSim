//
// Created by wsherman on 2/19/24.
//

#ifndef CIRSIM_COL_BEYOND_MAX_H
#define CIRSIM_COL_BEYOND_MAX_H

#include "col_next.h"
#include "../atom.h"
#include "../cell_atom.h"
#include "../lock_cell.h"

namespace cirsim {

class ColGasBeyondMax : public ColNext {
public:
    explicit ColGasBeyondMax(mpf_class next_collision_time, const LockCell &lock_cell,
                             CellAtom &cell_atom, LockCell *lock_cell_beyond);

    ~ColGasBeyondMax() override;

    [[nodiscard]] std::string ColName() const override;

    [[nodiscard]] std::string ColDetails() const override;

    void Apply(const ColApplyEnv &env) override;

protected:
    const LockCell &lock_cell_;
    CellAtom &cell_atom_;
    LockCell *lock_cell_beyond_;
};

} // namespace cirsim

#endif //CIRSIM_COL_BEYOND_MAX_H
