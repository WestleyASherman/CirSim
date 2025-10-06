//
// Created by wsherman on 6/14/25.
//

#ifndef REL_COUNT_TYPE_H
#define REL_COUNT_TYPE_H

#include <stdexcept>
#include <string>

namespace cirsim {

enum class RelCountType {
    SINGLE_COUNT,
    LOG_RATIO
};

class RelCount {
public:
    static std::logic_error TypeException(RelCountType type,
                                          const std::string& context);
};

} // namespace cirsim

#endif //REL_COUNT_TYPE_H
