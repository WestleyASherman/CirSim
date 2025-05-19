//
// Created by wsherman on 1/21/24.
//

#ifndef CIRSIM_CELL_CFG_H
#define CIRSIM_CELL_CFG_H

#include "entity_cfg.h"

namespace cirsim {

class CellCfg : public EntityCfg {
public:
    explicit CellCfg(std::string id, std::size_t cell_index);

    ~CellCfg() override;

    const std::size_t cell_index_;
};

}

#endif //CIRSIM_CELL_CFG_H
