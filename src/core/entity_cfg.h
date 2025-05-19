//
// Created by wsherman on 1/21/24.
//

#ifndef CIRSIM_ENTITY_CFG_H
#define CIRSIM_ENTITY_CFG_H

#include <string>

namespace cirsim {

class EntityCfg {
public:
    explicit EntityCfg(std::string id);

    virtual ~EntityCfg();

    const std::string id_;
};

} // namespace cirsim

#endif //CIRSIM_ENTITY_CFG_H
