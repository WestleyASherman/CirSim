//
// Created by wsherman on 1/20/24.
//

#ifndef CIRSIM_MPF_UTIL_H
#define CIRSIM_MPF_UTIL_H

#include <gmpxx.h>

#include <string>
#include <vector>

namespace cirsim {

class MpfUtil {
public:
    static std::string longDblToStr(long double value);

    static std::vector<mpf_class> CreateVector(const std::vector<std::string> &values);
};

} // namespace cirsim

#endif //CIRSIM_MPF_UTIL_H
