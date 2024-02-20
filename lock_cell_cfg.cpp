//
// Created by wsherman on 1/21/24.
//

#include "lock_cell_cfg.h"

#include <utility>

namespace cirsim {

LockCellCfg::LockCellCfg(std::string id, std::size_t cell_index,
                         std::string lock_timer_id, std::string cell_dim_id,
                         std::string grid_atom_id,
                         std::string inner_radius,
                         std::string outer_radius,
                         std::string piston_len)
        : CellCfg(std::move(id), cell_index),
          lock_timer_id_(std::move(lock_timer_id)),
          cell_dim_id_(std::move(cell_dim_id)),
          grid_atom_id_(std::move(grid_atom_id)),
          inner_radius_(std::move(inner_radius)),
          outer_radius_(std::move(outer_radius)),
          piston_len_(std::move(piston_len)) {
}

LockCellCfg::~LockCellCfg()
= default;

} // namespace cirsim
