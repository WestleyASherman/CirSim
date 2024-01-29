//
// Created by wsherman on 1/28/24.
//

#ifndef CIRSIM_CELL_ATOM_CFG_H
#define CIRSIM_CELL_ATOM_CFG_H

#include "atom_cfg.h"

namespace cirsim {

class CellAtomCfg : public AtomCfg {
public:
    explicit CellAtomCfg(std::string id);

    ~CellAtomCfg() override;
};

}

#endif //CIRSIM_CELL_ATOM_CFG_H
