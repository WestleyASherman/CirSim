//
// Created by wsherman on 2/24/24.
//

#ifndef CIRSIM_MOV_CELL_ATOM_PISTON_H
#define CIRSIM_MOV_CELL_ATOM_PISTON_H

#include "mov_finder.h"
#include "../col/col_next.h"

namespace cirsim {

class MovCellAtomPiston : public MovFinder {
public:
    explicit MovCellAtomPiston(Simulation& sim);

    ~MovCellAtomPiston() override;

    [[nodiscard]] std::string FinderName() const override;

    void NextCollision(std::unique_ptr<ColNext>& col) override;
};

} // namespace cirsim

#endif //CIRSIM_MOV_CELL_ATOM_PISTON_H
