//
// Created by wsherman on 1/21/24.
//

#ifndef CIRSIM_LOCK_CELL_CFG_H
#define CIRSIM_LOCK_CELL_CFG_H

#include "cell_cfg.h"

namespace cirsim {

class LockCellCfg : public CellCfg {
public:
    explicit LockCellCfg(std::string id, std::size_t cell_index,
                         std::string lock_timer_id);

    ~LockCellCfg() override;

    const std::string lock_timer_id_;
};

}

#endif //CIRSIM_LOCK_CELL_CFG_H
