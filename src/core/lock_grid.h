//
// Created by wsherman on 1/28/24.
//

#ifndef CIRSIM_LOCK_GRID_H
#define CIRSIM_LOCK_GRID_H

#include <gmpxx.h>
#include "lock_grid_cfg.h"
#include "entity.h"
#include "lock_timer.h"

namespace cirsim {

class LockGridCell;

class SimCounter;

class LockGrid : public Entity {
public:
    explicit LockGrid(const LockGridCfg &cfg, const LockTimer &lock_timer);

    ~LockGrid() override;

    [[nodiscard]] const mpf_class &GridMinX() const;

    [[nodiscard]] const mpf_class &GridMinY() const;

    [[nodiscard]] const mpf_class &GridMaxX() const;

    [[nodiscard]] const mpf_class &GridMaxY() const;

    [[nodiscard]] std::size_t CellIndex(std::size_t index_x, std::size_t index_y) const;

    [[nodiscard]] bool IsLocked() const;

    // lock timer
    const LockTimer &lock_timer_;
    // walls
    const std::vector<mpf_class> x_boundaries_;
    const std::vector<mpf_class> y_boundaries_;
    // cells
    std::vector<LockGridCell> all_cells_;
    std::vector<std::reference_wrapper<LockGridCell>> open_cells_;

protected:
    static std::vector<mpf_class> CreateBoundaries(std::size_t n_cells,
                                                   const mpf_class &grid_min,
                                                   const mpf_class &grid_max);

    static std::vector<LockGridCell> CreateAllCells(const LockGridCfg &cfg,
                                                    const std::vector<mpf_class> &x_boundaries,
                                                    const std::vector<mpf_class> &y_boundaries);

    static std::vector<std::reference_wrapper<LockGridCell>>
    CreateOpenCells(std::vector<LockGridCell> &all_cells);

    void ConnectCellsBeyond();

    const LockGridCfg &lock_grid_cfg_;

};

} // namespace cirsim

#endif //CIRSIM_LOCK_GRID_H
