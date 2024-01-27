//
// Created by wsherman on 1/20/24.
//

#include "col_apply_env.h"

namespace cirsim {

ColApplyEnv::ColApplyEnv(const SimCounter &sim_counter)
        : neg_one_("-1.0"),
          zero_("0.0"),
          half_("0.5"),
          one_("1.0"),
          two_("2.0"),
          sim_counter_(sim_counter) {
}

ColApplyEnv::~ColApplyEnv()
= default;

} // namespace cirsim
