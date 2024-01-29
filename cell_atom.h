//
// Created by wsherman on 1/28/24.
//

#ifndef CIRSIM_CELL_ATOM_H
#define CIRSIM_CELL_ATOM_H

#include "atom_cfg.h"
#include "cell_atom_cfg.h"
#include "atom.h"

namespace cirsim {

class SimCounter;

class CellAtom : public Atom {
public:
    explicit CellAtom(const CellAtomCfg &cfg);

    ~CellAtom() override;

protected:
    const CellAtomCfg &cell_atom_cfg_;

};

} // namespace cirsim

#endif //CIRSIM_CELL_ATOM_H
