//
// Created by wsherman on 1/20/24.
//

#include "col_none.h"

#include <utility>

namespace cirsim {

ColNone::ColNone(mpf_class next_collision_time)
        : ColNext(std::move(next_collision_time)) {
}

ColNone::~ColNone()
= default;

std::string ColNone::ColName() const {
    return "ColNone";
}

std::string ColNone::ColDetails() const {
    return "(No Details)";
}

void ColNone::Apply(const ColApplyEnv &env) {
    // Do nothing
}

} // namespace cirsim
