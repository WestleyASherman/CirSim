//
// Created by wsherman on 2/25/24.
//

#ifndef CIRSIM_MOV_GRID_ATOM_X_H
#define CIRSIM_MOV_GRID_ATOM_X_H

#include "mov_finder.h"
#include "../col/col_next.h"

namespace cirsim {

class MovGridAtomX : public MovFinder {
public:
    explicit MovGridAtomX(Simulation& sim);

    ~MovGridAtomX() override;

    [[nodiscard]] std::string FinderName() const override;

    void NextCollision(std::unique_ptr<ColNext>& col) override;
};

} // namespace cirsim

#endif //CIRSIM_MOV_GRID_ATOM_X_H
