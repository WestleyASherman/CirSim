//
// Created by wsherman on 1/21/24.
//

#ifndef CIRSIM_CELL_DIM_H
#define CIRSIM_CELL_DIM_H

#include <vector>
#include "cell_dim_cfg.h"
#include "entity.h"
#include "vec_dbl.h"
#include "vec.h"

namespace cirsim {

class SimCounter;

class CellDim : public Entity {
public:
    explicit CellDim(const CellDimCfg &cfg);

    ~CellDim() override;

    [[nodiscard]] Vec GetRevPoint(std::size_t cell_index,
                                  const mpf_class &radius) const;

    [[nodiscard]] Vec GetCenPoint(std::size_t cell_index,
                                  const mpf_class &radius) const;

    [[nodiscard]] Vec GetFwdPoint(std::size_t cell_index,
                                  const mpf_class &radius) const;

    [[nodiscard]] Vec GetPistonDir(std::size_t cell_index) const;

    [[nodiscard]] Vec GetPistonRod(std::size_t cell_index,
                                   const mpf_class &piston_len) const;

protected:
    [[nodiscard]] Vec GetPoint(std::size_t cell_index,
                               const mpf_class &radius,
                               std::size_t dir_offset) const;

    static std::vector<Vec> CreateDirsByIndex(const CellDimCfg &cfg);

    const CellDimCfg &cell_dim_cfg_;

    const std::vector<Vec> dirs_by_index_;
};

} // namespace cirsim

#endif //CIRSIM_CELL_DIM_H
