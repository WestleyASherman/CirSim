//
// Created by wsherman on 2/19/24.
//

#ifndef CIRSIM_COL_BEYOND_MAX_H
#define CIRSIM_COL_BEYOND_MAX_H

#include "col_next.h"
#include "../atom.h"
#include "../cell_atom.h"

namespace cirsim {

class ColGasBeyondMax : public ColNext {
public:
    explicit ColGasBeyondMax(mpf_class next_collision_time, CellAtom &cell_atom,
                             std::size_t cell_index_beyond);

    ~ColGasBeyondMax() override;

    void Apply(const ColApplyEnv &env) override;

protected:
    CellAtom &cell_atom_;
    const std::size_t cell_index_beyond_;
};

} // namespace cirsim

#endif //CIRSIM_COL_BEYOND_MAX_H
