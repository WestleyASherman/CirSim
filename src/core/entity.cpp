//
// Created by wsherman on 1/21/24.
//

#include "entity.h"

namespace cirsim {

Entity::Entity(const EntityCfg &entity_cfg)
        : entity_cfg_(entity_cfg) {
}

Entity::~Entity()
= default;

std::string Entity::GetId() const {
    return entity_cfg_.id_;
}

} // namespace cirsim
