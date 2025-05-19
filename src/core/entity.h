//
// Created by wsherman on 1/21/24.
//

#ifndef CIRSIM_ENTITY_H
#define CIRSIM_ENTITY_H

#include <string>
#include <memory>

#include "entity_cfg.h"

namespace cirsim {

class Entity {
public:
    explicit Entity(const EntityCfg &entity_cfg);

    virtual ~Entity();

    [[nodiscard]] std::string GetId() const;

protected:
    const EntityCfg &entity_cfg_;
};

} // namespace cirsim

#endif //CIRSIM_ENTITY_H
