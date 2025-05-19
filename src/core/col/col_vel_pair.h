//
// Created by wsherman on 2/24/24.
//

#ifndef CIRSIM_COL_VEL_PAIR_H
#define CIRSIM_COL_VEL_PAIR_H

#include <gmpxx.h>

namespace cirsim {

class ColVelPair {
public:
    ColVelPair(mpf_class v1, mpf_class v2);

    virtual ~ColVelPair();

    static ColVelPair Collide(const mpf_class &m1, const mpf_class &m2,
                              const mpf_class &v1, const mpf_class &v2);

    const mpf_class v1_;
    const mpf_class v2_;
};

} // namespace cirsim

#endif //CIRSIM_COL_VEL_PAIR_H
