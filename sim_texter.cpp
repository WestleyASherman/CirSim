//
// Created by wsherman on 1/20/24.
//

#include "sim_texter.h"

#include <sstream>

namespace cirsim {

SimTexter::SimTexter(Simulation &sim)
        : sim_(sim) {
}

SimTexter::~SimTexter()
= default;

std::string SimTexter::Text() const {
    std::stringstream ss;

    return ss.str();
}

} // namespace cirsim
