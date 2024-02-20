//
// Created by wsherman on 2/10/24.
//

#include "vec_dbl.h"

namespace cirsim {

VecDbl::VecDbl(const Vec &vec)
        : VecDbl(vec.x().get_d(),
                 vec.y().get_d()) {
}

VecDbl::VecDbl(double x, double y)
        : x_(x),
          y_(y) {
}

VecDbl::~VecDbl()
= default;

const double &VecDbl::x() const {
    return x_;
}

const double &VecDbl::y() const {
    return y_;
}

VecDbl VecDbl::Add(const VecDbl &v1, const VecDbl &v2) {
    return VecDbl(v1.x_ + v2.x_, v1.y_ + v2.y_);
}

} // namespace cirsim
