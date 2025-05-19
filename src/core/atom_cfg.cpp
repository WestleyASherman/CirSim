//
// Created by wsherman on 1/28/24.
//

#include "atom_cfg.h"

#include <utility>

namespace cirsim {

AtomCfg::AtomCfg(std::string id)
        : EntityCfg(std::move(id)) {
}

AtomCfg::~AtomCfg()
= default;

} // namespace cirsim
