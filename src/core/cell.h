//
// Created by wsherman on 1/21/24.
//

#ifndef CIRSIM_CELL_H
#define CIRSIM_CELL_H

#include "cell_cfg.h"
#include "entity.h"

namespace cirsim {

class SimCounter;

class Cell : public Entity {
public:
    explicit Cell(const CellCfg &cfg);

    ~Cell() override;

protected:
    const CellCfg &cell_cfg_;

};

} // namespace cirsim

#endif //CIRSIM_CELL_H
