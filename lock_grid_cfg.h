//
// Created by wsherman on 1/28/24.
//

#ifndef CIRSIM_LOCK_GRID_CFG_H
#define CIRSIM_LOCK_GRID_CFG_H

#include "entity_cfg.h"

namespace cirsim {

class LockGridCfg : public EntityCfg {
public:
    explicit LockGridCfg(std::string id, std::string lock_timer_id);

    ~LockGridCfg() override;

    const std::string lock_timer_id_;
};

}

#endif //CIRSIM_LOCK_GRID_CFG_H
