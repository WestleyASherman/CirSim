//
// Created by wsherman on 1/28/24.
//

#ifndef CIRSIM_GRID_ATOM_CFG_H
#define CIRSIM_GRID_ATOM_CFG_H

#include "atom_cfg.h"
#include "vec.h"

namespace cirsim {

class GridAtomCfg : public AtomCfg {
public:
    explicit GridAtomCfg(std::string id, std::string lock_grid_id,
                         std::string mass, const Vec& pos, const Vec& vel);

    ~GridAtomCfg() override;

    const std::string lock_grid_id_;
    const std::string mass_;
    const Vec pos_;
    const Vec vel_;
};

}

#endif //CIRSIM_GRID_ATOM_CFG_H
