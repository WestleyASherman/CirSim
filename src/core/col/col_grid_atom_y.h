//
// Created by wsherman on 3/2/24.
//

#ifndef CIRSIM_COL_GRID_ATOM_Y_H
#define CIRSIM_COL_GRID_ATOM_Y_H

#include "col_next.h"
#include "../grid_atom.h"

namespace cirsim {

class ColGridAtomY : public ColNext {
public:
    explicit ColGridAtomY(mpf_class next_collision_time, GridAtom& grid_atom);

    ~ColGridAtomY() override;

    [[nodiscard]] std::string ColName() const override;

    [[nodiscard]] std::string ColDetails() const override;

    void Apply(const ColApplyEnv& env) override;

protected:
    GridAtom& grid_atom_;
};

} // namespace cirsim

#endif //CIRSIM_COL_GRID_ATOM_Y_H
