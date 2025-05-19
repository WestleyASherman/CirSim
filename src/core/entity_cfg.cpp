//
// Created by wsherman on 1/21/24.
//

#include "entity_cfg.h"

#include <utility>

namespace cirsim {

EntityCfg::EntityCfg(std::string id)
        : id_(std::move(id)) {
}

EntityCfg::~EntityCfg()
= default;

} // namespace cirsim
