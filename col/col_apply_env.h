//
// Created by wsherman on 1/20/24.
//

#ifndef CIRSIM_COL_APPLY_ENV_H
#define CIRSIM_COL_APPLY_ENV_H

#include <gmpxx.h>

namespace cirsim {

class SimCounter;

class ColApplyEnv {
public:
    explicit ColApplyEnv(const SimCounter &sim_counter);

    virtual ~ColApplyEnv();

    const SimCounter &sim_counter_;
};

} // namespace cirsim

#endif //CIRSIM_COL_APPLY_ENV_H
