//
// Created by wsherman on 1/20/24.
//

#include "initial_configs.h"
#include "configs.h"

namespace cirsim {

std::shared_ptr<Config> InitialConfigs::Create0(const std::string &cfg_file_name) {
    std::shared_ptr<Config> cfg = std::make_shared<Config>(cfg_file_name);
    cfg->description_ = "0: initial config";

    std::size_t n_cells = 16;
    std::string lock_timer_id = "LockTimer";
    std::string cell_dim_id = "CellDim";

    cfg->cell_dims_.reserve(1);
    cfg->cell_dims_.emplace_back(cell_dim_id, n_cells);

    cfg->lock_cells_.reserve(n_cells);
    for (std::size_t cell_index = 0; cell_index < n_cells; ++cell_index) {
        std::string cell_id = Configs::CreateId("LockCell", cell_index);
        cfg->lock_cells_.emplace_back(cell_id, cell_index, lock_timer_id);
    }


    return cfg;
}

} // namespace cirsim
