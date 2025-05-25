//
// Created by wsherman on 1/28/24.
//

#ifndef CIRSIM_LOCK_GRID_CFG_H
#define CIRSIM_LOCK_GRID_CFG_H

#include "entity_cfg.h"
#include "vec.h"

namespace cirsim {

class LockGridCfg : public EntityCfg {
public:
    explicit LockGridCfg(std::string id, std::string lock_timer_id,
                         std::size_t n_cells_x, std::size_t n_cells_y,
                         const Vec& grid_min, const Vec& grid_max,
                         std::string radius);

    ~LockGridCfg() override;

    const std::string lock_timer_id_;
    const std::size_t n_cells_x_;
    const std::size_t n_cells_y_;
    const Vec grid_min_;
    const Vec grid_max_;
    const std::string radius_;
};

}

#endif //CIRSIM_LOCK_GRID_CFG_H
