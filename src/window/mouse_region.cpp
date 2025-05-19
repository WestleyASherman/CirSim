//
// Created by wsherman on 1/20/24.
//

#include "mouse_region.h"

#include <utility>

namespace cirsim {

MouseRegion::MouseRegion(std::string text,
                         gdouble x_min, gdouble x_max,
                         gdouble y_min, gdouble y_max)
        : text_(std::move(text)),
          x_min_(x_min),
          x_max_(x_max),
          y_min_(y_min),
          y_max_(y_max) {
}

MouseRegion::~MouseRegion()
= default;

bool MouseRegion::Contains(gdouble x, gdouble y) const {
    return x_min_ <= x && x <= x_max_
           && y_min_ <= y && y <= y_max_;
}

} // namespace cirsim
