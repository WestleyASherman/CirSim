//
// Created by wsherman on 1/28/24.
//

#ifndef CIRSIM_GRID_ATOM_H
#define CIRSIM_GRID_ATOM_H

#include "atom_cfg.h"
#include "grid_atom_cfg.h"
#include "atom.h"

namespace cirsim {

class SimCounter;

class GridAtom : public Atom {
public:
    explicit GridAtom(const GridAtomCfg &cfg);

    ~GridAtom() override;

    void MovePosByTime(const mpf_class &time_increment);

protected:
    const GridAtomCfg &grid_atom_cfg_;

public:
    const mpf_class mass_;
    Vec pos_;
    Vec vel_;
};

} // namespace cirsim

#endif //CIRSIM_GRID_ATOM_H
