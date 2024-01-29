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

Vec Vec::Add(const Vec &v1, const Vec &v2) {
    return Vec(v1.x_ + v2.x_, v1.y_ + v2.y_);
}

} // namespace cirsim
