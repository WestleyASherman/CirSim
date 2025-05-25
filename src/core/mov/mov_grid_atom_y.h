//
// Created by wsherman on 3/2/24.
//

#ifndef CIRSIM_MOV_GRID_ATOM_Y_H
#define CIRSIM_MOV_GRID_ATOM_Y_H

#include "mov_finder.h"
#include "../col/col_next.h"

namespace cirsim {

class MovGridAtomY : public MovFinder {
public:
    explicit MovGridAtomY(Simulation& sim);

    ~MovGridAtomY() override;

    [[nodiscard]] std::string FinderName() const override;

    void NextCollision(std::unique_ptr<ColNext>& col) override;
};

} // namespace cirsim

#endif //CIRSIM_MOV_GRID_ATOM_Y_H
