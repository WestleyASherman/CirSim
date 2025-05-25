//
// Created by wsherman on 2/19/24.
//

#ifndef CIRSIM_MOV_BEYOND_WALL_H
#define CIRSIM_MOV_BEYOND_WALL_H

#include "mov_finder.h"
#include "../col/col_next.h"

namespace cirsim {

class MovBeyondWall : public MovFinder {
public:
    explicit MovBeyondWall(Simulation& sim);

    ~MovBeyondWall() override;

    [[nodiscard]] std::string FinderName() const override;

    void NextCollision(std::unique_ptr<ColNext>& col) override;
};

} // namespace cirsim

#endif //CIRSIM_MOV_BEYOND_WALL_H
