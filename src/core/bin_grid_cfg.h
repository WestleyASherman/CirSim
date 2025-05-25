//
// Created by wsherman on 3/9/24.
//

#ifndef CIRSIM_BIN_GRID_CFG_H
#define CIRSIM_BIN_GRID_CFG_H

#include <vector>
#include "entity_cfg.h"
#include "vec.h"

namespace cirsim {

class BinGridCfg : public EntityCfg {
public:
    explicit BinGridCfg(std::string id, std::string name,
                        std::vector<std::string> cell_atom_ids,
                        std::vector<std::string> grid_atom_ids,
                        std::size_t n_cells_x, std::size_t n_cells_y,
                        const Vec& grid_min, const Vec& grid_max,
                        long grid_lock_iteration);

    ~BinGridCfg() override;

    const std::string name_;
    const std::vector<std::string> cell_atom_ids_;
    const std::vector<std::string> grid_atom_ids_;
    const std::size_t n_cells_x_;
    const std::size_t n_cells_y_;
    const Vec grid_min_;
    const Vec grid_max_;
    const long grid_lock_iteration_;
};

} // namespace cirsim

#endif //CIRSIM_BIN_GRID_CFG_H
