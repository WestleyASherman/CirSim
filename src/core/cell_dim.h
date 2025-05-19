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
protected:
    static const std::size_t DIR_OFFSET_REV;
    static const std::size_t DIR_OFFSET_CEN;
    static const std::size_t DIR_OFFSET_FWD;

public:
    explicit CellDim(const CellDimCfg &cfg);

    ~CellDim() override;

    [[nodiscard]] Vec GetRevVertex(std::size_t cell_index,
                                   const mpf_class &cell_radius) const;

    [[nodiscard]] Vec GetFwdVertex(std::size_t cell_index,
                                   const mpf_class &cell_radius) const;

    [[nodiscard]] Vec GetCellMidpoint(std::size_t cell_index,
                                      const mpf_class &cell_radius) const;

    [[nodiscard]] Vec GetPistonDir(std::size_t cell_index) const;

    [[nodiscard]] Vec GetPistonRod(std::size_t cell_index,
                                   const mpf_class &piston_len) const;

protected:
    [[nodiscard]] Vec GetPoint(std::size_t cell_index,
                               const mpf_class &radius,
                               std::size_t dir_offset) const;

    static mpf_class CalcVertexRadiusScale(const CellDimCfg &cfg);

    static std::vector<Vec> CreateDirsByIndex(const CellDimCfg &cfg);

    const CellDimCfg &cell_dim_cfg_;
    const mpf_class vertex_radius_scale_;
    const std::vector<Vec> dirs_by_index_;
};

} // namespace cirsim

#endif //CIRSIM_CELL_DIM_H
