//
// Created by wsherman on 3/9/24.
//

#include "plot.h"

namespace cirsim {

Plot::Plot(Window &window)
        : PosDrawing(window) {
}

Plot::~Plot()
= default;

std::string Plot::CreateName(const std::string &base_name,
                             const std::string &name_suffix) {
    std::stringstream ss;
    ss << base_name << name_suffix;
    return ss.str();
}

} // namespace cirsim
