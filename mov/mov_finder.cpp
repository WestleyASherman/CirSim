//
// Created by wsherman on 1/20/24.
//

#include "mov_finder.h"

namespace cirsim {

MovFinder::MovFinder(Simulation &sim)
        : sim_(sim),
          neg_one_("-1.0"),
          zero_("0.0"),
          half_("0.5"),
          one_("1.0"),
          two_("2.0"),
          pos_tol_("1e-20") {
}

MovFinder::~MovFinder()
= default;

} // namespace cirsim
