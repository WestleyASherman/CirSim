//
// Created by wsherman on 1/28/24.
//

#ifndef CIRSIM_CELL_ATOM_CFG_H
#define CIRSIM_CELL_ATOM_CFG_H

#include "atom_cfg.h"

namespace cirsim {

class CellAtomCfg : public AtomCfg {
public:
    explicit CellAtomCfg(std::string id, std::string mass,
                         std::string starting_cell_id,
                         std::string pos, std::string vel);

    ~CellAtomCfg() override;

    const std::string mass_;
    const std::string starting_cell_id_;
    const std::string pos_;
    const std::string vel_;
};

}

#endif //CIRSIM_CELL_ATOM_CFG_H
