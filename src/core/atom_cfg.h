//
// Created by wsherman on 1/28/24.
//

#ifndef CIRSIM_ATOM_CFG_H
#define CIRSIM_ATOM_CFG_H

#include "entity_cfg.h"

namespace cirsim {

class AtomCfg : public EntityCfg {
public:
    explicit AtomCfg(std::string id);

    ~AtomCfg() override;
};

}

#endif //CIRSIM_ATOM_CFG_H
