//
// Created by wsherman on 1/20/24.
//

#include "col_apply_env.h"

namespace cirsim {

ColApplyEnv::ColApplyEnv(const SimCounter &sim_counter)
        : sim_counter_(sim_counter) {
}

ColApplyEnv::~ColApplyEnv()
= default;

} // namespace cirsim
