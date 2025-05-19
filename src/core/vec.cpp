//
// Created by wsherman on 1/28/24.
//

#include "vec.h"

#include <utility>

namespace cirsim {

Vec::Vec(mpf_class x, mpf_class y)
        : x_(std::move(x)),
          y_(std::move(y)) {
}

Vec::Vec(const std::string &x, const std::string &y)
        : x_(x),
          y_(y) {
};

Vec::~Vec()
= default;

const mpf_class &Vec::x() const {
    return x_;
}

const mpf_class &Vec::y() const {
    return y_;
}

mpf_class Vec::lenSq() const {
    return x_ * x_ + y_ * y_;
}

Vec Vec::DeriveNegX() const {
    return Vec(-x_, y_);
}

Vec Vec::DeriveNegY() const {
    return Vec(x_, -y_);
}

Vec Vec::Scale(const mpf_class &scale_factor, const Vec &vec) {
    return Vec(scale_factor * vec.x_, scale_factor * vec.y_);
}

Vec Vec::Add(const Vec &v1, const Vec &v2) {
    return Vec(v1.x_ + v2.x_, v1.y_ + v2.y_);
}

Vec Vec::Midpoint(const Vec &v1, const Vec &v2) {
    mpf_class half("0.5");
    mpf_class x = half * (v1.x_ + v2.x_);
    mpf_class y = half * (v1.y_ + v2.y_);
    return Vec(x, y);
}

mpf_class Vec::Dot(const Vec &v1, const Vec &v2) {
    return v1.x_ * v2.x_ + v1.y_ * v2.y_;
}

} // namespace cirsim
