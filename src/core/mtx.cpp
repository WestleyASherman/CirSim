//
// Created by wsherman on 3/24/24.
//

#include "mtx.h"

namespace cirsim {

Mtx::Mtx(const Vec& dir_y)
        : Mtx(Vec(dir_y.y(), -dir_y.x()), dir_y) {
}

Mtx::Mtx(const Vec& dir_x, const Vec& dir_y)
        : dir_x_(dir_x),
          dir_y_(dir_y) {
}

Mtx::~Mtx()
= default;

Vec Mtx::Mul(const Vec& vec) const {
        return Vec(
                Vec::Dot(dir_x_, vec),
                Vec::Dot(dir_y_, vec));
}

} // namespace cirsim
