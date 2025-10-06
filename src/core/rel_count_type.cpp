//
// Created by wsherman on 6/14/25.
//

#include "rel_count_type.h"

#include <sstream>
#include <stdexcept>

namespace cirsim {

std::logic_error RelCount::TypeException(RelCountType rel_count_type,
                                         const std::string& context) {
    std::ostringstream message_stream;
    message_stream << context << ": RelCountType: ";
    switch (rel_count_type) {
        case RelCountType::SINGLE_COUNT:
            message_stream << "SINGLE_COUNT";
        case RelCountType::LOG_RATIO:
            message_stream << "LOG_RATIO";
        default:
            message_stream << "UNKNOWN";
    }
    return std::logic_error(message_stream.str());
}

} // namespace cirsim
