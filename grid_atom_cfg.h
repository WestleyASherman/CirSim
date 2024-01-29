//
// Created by wsherman on 1/28/24.
//

#ifndef CIRSIM_GRID_ATOM_CFG_H
#define CIRSIM_GRID_ATOM_CFG_H

#include "atom_cfg.h"

namespace cirsim {

class GridAtomCfg : public AtomCfg {
public:
    explicit GridAtomCfg(std::string id);

    ~GridAtomCfg() override;
};

}

#endif //CIRSIM_GRID_ATOM_CFG_H
