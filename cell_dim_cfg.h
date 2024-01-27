// Created by wsherman on 1/21/24.
//

#ifndef CIRSIM_CELL_DIM_CFG_H
#define CIRSIM_CELL_DIM_CFG_H

#include "entity_cfg.h"

namespace cirsim {

class CellDimCfg : public EntityCfg {
public:
    explicit CellDimCfg(std::string id, std::size_t n_cells);

    ~CellDimCfg() override;

    const std::size_t n_cells_;
};

} // namespace cirsim

#endif //CIRSIM_CELL_DIM_CFG_H
