//
// Created by wsherman on 1/27/24.
//

#ifndef CIRSIM_TIME_SPAN_H
#define CIRSIM_TIME_SPAN_H

#include <cstddef>

namespace cirsim {

class TimeSpan {
public:
    explicit TimeSpan(std::size_t start, std::size_t end);

    virtual ~TimeSpan();

    [[nodiscard]] bool Contains(std::size_t time_point) const;

protected:
    const std::size_t start_;
    const std::size_t end_;
};

}

#endif //CIRSIM_TIME_SPAN_H
