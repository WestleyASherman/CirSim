//
// Created by wsherman on 1/20/24.
//

#ifndef CIRSIM_MOV_FINDER_H
#define CIRSIM_MOV_FINDER_H

#include <memory>

#include "../col/col_next.h"

namespace cirsim {

class Simulation;

class MovFinder {
public:
    explicit MovFinder(Simulation &sim);

    virtual ~MovFinder();

    [[nodiscard]] virtual std::string FinderName() const = 0;

    virtual void NextCollision(std::unique_ptr<ColNext> &col) = 0;

    Simulation &sim_;

    const mpf_class pos_tol_;
};

} // namespace cirsim

#endif //CIRSIM_MOV_FINDER_H
