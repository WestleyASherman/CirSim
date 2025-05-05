//
// Created by wsherman on 1/27/24.
//

#include "time_span.h"

namespace cirsim {

TimeSpan::TimeSpan(std::size_t start, std::size_t end)
        : start_(start),
          end_(end),
          length_(end - start + 1) {
}

TimeSpan::~TimeSpan()
= default;

bool TimeSpan::Contains(std::size_t time_point) const {
    return start_ <= time_point && time_point <= end_;
}

bool TimeSpan::IsAfterSpanStart(std::size_t time_point, std::size_t time_after) const {
    return time_after < length_ && time_point == (start_ + time_after);
}

bool TimeSpan::IsBeforeSpanEnd(std::size_t time_point, std::size_t time_before) const {
    return time_before < length_ && time_point == (end_ - time_before);
}

} // namespace cirsim
