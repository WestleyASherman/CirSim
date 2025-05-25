//
// Created by wsherman on 3/24/24.
//

#ifndef CIRSIM_MTX_H
#define CIRSIM_MTX_H

#include "vec.h"

namespace cirsim {

class Mtx {
public:
    explicit Mtx(const Vec& dir_y);

    explicit Mtx(const Vec& dir_x, const Vec& dir_y);

    virtual ~Mtx();

    [[nodiscard]] Vec Mul(const Vec& vec) const;

protected:
    const Vec dir_x_;
    const Vec dir_y_;
};

} // namespace cirsim

#endif //CIRSIM_MTX_H
