//
// Created by wsherman on 2/24/24.
//

#include "col_vel_pair.h"

#include <utility>

namespace cirsim {

ColVelPair::ColVelPair(mpf_class v1, mpf_class v2)
        : v1_(std::move(v1)),
          v2_(std::move(v2)) {
}

ColVelPair::~ColVelPair()
= default;

ColVelPair ColVelPair::Collide(const mpf_class &m1, const mpf_class &m2,
                               const mpf_class &v1, const mpf_class &v2) {
    // ~/p02/python/learn/gui181208D/magnet comb.py
    //
    // v1f = ((m1 - m2) / mt) * v1i + ((2 * m2) / mt) * v2i
    // v2f = ((2 * m1) / mt) * v1i + ((m2 - m1) / mt) * v2i
    //
    // const mpf_class ei = mh * vhi * vhi + ml * vli * vli;
    // std::cout << "ei: " << std::setprecision(20) << ei << '\n';
    //
    // const mpf_class ef = mh * vhf * vhf + ml * vlf * vlf;
    // std::cout << "ef: " << std::setprecision(20) << ef << '\n';
    // std::cout << std::endl;
    //
    mpf_class mt = m1 + m2;
    return {
            ((m1 - m2) / mt) * v1 + ((m2 + m2) / mt) * v2,
            ((m1 + m1) / mt) * v1 + ((m2 - m1) / mt) * v2
    };
}

} // namespace cirsim
