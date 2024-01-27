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

    virtual void NextCollision(std::unique_ptr<ColNext> &col) = 0;

    Simulation &sim_;

    const mpf_class neg_one_;
    const mpf_class zero_;
    const mpf_class half_;
    const mpf_class one_;
    const mpf_class two_;
    const mpf_class pos_tol_;
};

} // namespace cirsim

#endif //CIRSIM_MOV_FINDER_H
