//
// Created by wsherman on 1/28/24.
//

#include "lock_timer.h"

namespace cirsim {

LockTimer::LockTimer(const LockTimerCfg &cfg)
        : Entity(cfg),
          lock_timer_cfg_(cfg) {
}

LockTimer::~LockTimer()
= default;

} // namespace cirsim
