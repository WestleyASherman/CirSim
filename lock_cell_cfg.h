//
// Created by wsherman on 1/21/24.
//

#ifndef CIRSIM_LOCK_CELL_CFG_H
#define CIRSIM_LOCK_CELL_CFG_H

#include <gmpxx.h>
#include "cell_cfg.h"

namespace cirsim {

class LockCellCfg : public CellCfg {
public:
    explicit LockCellCfg(std::string id, std::size_t cell_index,
                         std::string lock_timer_id, std::string cell_dim_id,
                         std::string grid_atom_id,
                         std::string inner_radius,
                         std::string outer_radius,
                         std::string piston_len);

    ~LockCellCfg() override;

    const std::string lock_timer_id_;
    const std::string cell_dim_id_;
    const std::string grid_atom_id_;
    const std::string inner_radius_;
    const std::string outer_radius_;
    const std::string piston_len_;
};

}

#endif //CIRSIM_LOCK_CELL_CFG_H
