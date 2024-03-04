//
// Created by wsherman on 1/27/24.
//

#include "time_span.h"

namespace cirsim {

TimeSpan::TimeSpan(std::size_t start, std::size_t end)
        : start_(start),
          end_(end) {
}

TimeSpan::~TimeSpan()
= default;

bool TimeSpan::Contains(std::size_t time_point) const {
    return start_ <= time_point && time_point <= end_;
}

} // namespace cirsim
