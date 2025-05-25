//
// Created by wsherman on 1/28/24.
//

#ifndef CIRSIM_VEC_H
#define CIRSIM_VEC_H

#include <gmpxx.h>

namespace cirsim {

class Vec {
public:
    explicit Vec(mpf_class x, mpf_class y);

    explicit Vec(const std::string& x, const std::string& y);

    virtual ~Vec();

    [[nodiscard]] const mpf_class& x() const;

    [[nodiscard]] const mpf_class& y() const;

    [[nodiscard]] mpf_class lenSq() const;

    [[nodiscard]] Vec DeriveNegX() const;

    [[nodiscard]] Vec DeriveNegY() const;

    static Vec Scale(const mpf_class& scale_factor, const Vec& vec);

    static Vec Add(const Vec& v1, const Vec& v2);

    static Vec Midpoint(const Vec& v1, const Vec& v2);

    static mpf_class Dot(const Vec& v1, const Vec& v2);

protected:
    mpf_class x_;
    mpf_class y_;
};

} // namespace cirsim

#endif //CIRSIM_VEC_H
