//
// Created by wsherman on 1/20/24.
//

#include "col_next.h"

#include <utility>

namespace cirsim {

ColNext::ColNext(mpf_class next_collision_time)
        : next_collision_time_(std::move(next_collision_time)) {
}

ColNext::~ColNext()
= default;

} // namespace cirsim
