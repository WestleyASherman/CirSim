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

    const mpf_class neg_one_;
    const mpf_class zero_;
    const mpf_class half_;
    const mpf_class one_;
    const mpf_class two_;
    //
    const SimCounter &sim_counter_;
};

} // namespace cirsim

#endif //CIRSIM_COL_APPLY_ENV_H
