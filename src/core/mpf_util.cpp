//
// Created by wsherman on 1/20/24.
//

#include "mpf_util.h"

#include <iomanip>

namespace cirsim {

std::string MpfUtil::longDblToStr(long double value) {
    std::stringstream ss;
    ss << std::setprecision(36) << value;
    return ss.str();
}

std::vector<mpf_class> MpfUtil::CreateVector(const std::vector<std::string>& text_values) {
    std::vector<mpf_class> mpf_values;
    mpf_values.reserve(text_values.size());
    for (const std::string& text_value : text_values) {
        mpf_values.emplace_back(text_value);
    }
    return mpf_values;
}

} // namespace cirsim
