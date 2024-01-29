//
// Created by wsherman on 1/28/24.
//

#ifndef CIRSIM_LOCK_GRID_H
#define CIRSIM_LOCK_GRID_H

#include "lock_grid_cfg.h"
#include "entity.h"

namespace cirsim {

class SimCounter;

class LockGrid : public Entity {
public:
    explicit LockGrid(const LockGridCfg &cfg);

    ~LockGrid() override;

protected:
    const LockGridCfg &lock_grid_cfg_;

};

} // namespace cirsim

#endif //CIRSIM_LOCK_GRID_H
