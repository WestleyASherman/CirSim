//
// Created by wsherman on 1/21/24.
//

#ifndef CIRSIM_LOCK_CELL_H
#define CIRSIM_LOCK_CELL_H

#include "lock_cell_cfg.h"
#include "cell.h"

namespace cirsim {

class SimCounter;

class LockCell : public Cell {
public:
    explicit LockCell(const LockCellCfg &cfg);

    ~LockCell() override;

protected:
    const LockCellCfg &lock_cell_cfg_;

};

} // namespace cirsim

#endif //CIRSIM_LOCK_CELL_H
