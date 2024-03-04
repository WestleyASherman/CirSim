//
// Created by wsherman on 1/28/24.
//

#ifndef CIRSIM_CELL_ATOM_H
#define CIRSIM_CELL_ATOM_H

#include <gmpxx.h>
#include "atom_cfg.h"
#include "cell_atom_cfg.h"
#include "atom.h"

namespace cirsim {

class SimCounter;

class CellAtom : public Atom {
public:
    explicit CellAtom(const CellAtomCfg &cfg);

    ~CellAtom() override;

    [[nodiscard]] mpf_class CalcKinEnergy() const override;

    void MovePosByTime(const mpf_class &time_increment);

protected:
    const CellAtomCfg &cell_atom_cfg_;

public:
    const mpf_class mass_;
    std::size_t cell_index_;
    mpf_class pos_;
    mpf_class vel_;
};

} // namespace cirsim

#endif //CIRSIM_CELL_ATOM_H
