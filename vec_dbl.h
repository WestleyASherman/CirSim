//
// Created by wsherman on 2/10/24.
//

#ifndef CIRSIM_VEC_DBL_H
#define CIRSIM_VEC_DBL_H

#include "vec.h"

namespace cirsim {

class VecDbl {
public:
    explicit VecDbl(const Vec &vec);

    explicit VecDbl(double x, double y);

    virtual ~VecDbl();

    [[nodiscard]] const double &x() const;

    [[nodiscard]] const double &y() const;

    static VecDbl Add(const VecDbl &v1, const VecDbl &v2);

protected:
    const double x_;
    const double y_;
};

} // namespace cirsim

#endif //CIRSIM_VEC_DBL_H
