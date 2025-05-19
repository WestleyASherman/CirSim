//
// Created by wsherman on 1/20/24.
//

#include "mov_finder.h"

namespace cirsim {

MovFinder::MovFinder(Simulation &sim)
        : sim_(sim),
          pos_tol_("1e-20") {
}

MovFinder::~MovFinder()
= default;

} // namespace cirsim
