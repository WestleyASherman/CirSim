//
// Created by wsherman on 1/20/24.
//

#ifndef CIRSIM_COL_NEXT_H
#define CIRSIM_COL_NEXT_H

#include <gmpxx.h>

#include "col_apply_env.h"

namespace cirsim {

class ColNext {
public:
    explicit ColNext(mpf_class next_collision_time);

    virtual ~ColNext();

    [[nodiscard]] virtual std::string ColName() const = 0;

    [[nodiscard]] virtual std::string ColDetails() const = 0;

    virtual void Apply(const ColApplyEnv& env) = 0;

    const mpf_class next_collision_time_;
};

} // namespace cirsim

#endif //CIRSIM_COL_NEXT_H
