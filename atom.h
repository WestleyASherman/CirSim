//
// Created by wsherman on 1/28/24.
//

#ifndef CIRSIM_ATOM_H
#define CIRSIM_ATOM_H

#include <gmpxx.h>
#include "atom_cfg.h"
#include "entity.h"

namespace cirsim {

class SimCounter;

class Atom : public Entity {
public:
    explicit Atom(const AtomCfg &cfg);

    ~Atom() override;

    [[nodiscard]] virtual mpf_class CalcKinEnergy() const = 0;

protected:
    const AtomCfg &atom_cfg_;

    const mpf_class half_;
};

} // namespace cirsim

#endif //CIRSIM_ATOM_H
