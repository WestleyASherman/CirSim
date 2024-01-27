//
// Created by wsherman on 1/21/24.
//

#ifndef CIRSIM_CELL_DIM_H
#define CIRSIM_CELL_DIM_H

#include "cell_dim_cfg.h"
#include "entity.h"

namespace cirsim {

class SimCounter;

class CellDim : public Entity {
public:
    explicit CellDim(const CellDimCfg &cfg);

    ~CellDim() override;

protected:
    const CellDimCfg &cell_dim_cfg_;

};

} // namespace cirsim



#endif //CIRSIM_CELL_DIM_H
