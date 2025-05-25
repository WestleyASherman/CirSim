//
// Created by wsherman on 1/20/24.
//

#ifndef CIRSIM_COL_NONE_H
#define CIRSIM_COL_NONE_H

#include "col_next.h"

namespace cirsim {

class ColNone : public ColNext {
public:
    explicit ColNone(mpf_class next_collision_time);

    ~ColNone() override;

    [[nodiscard]] std::string ColName() const override;

    [[nodiscard]] std::string ColDetails() const override;

    void Apply(const ColApplyEnv& env) override;
};

} // namespace cirsim

#endif //CIRSIM_COL_NONE_H
