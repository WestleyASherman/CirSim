//
// Created by wsherman on 1/28/24.
//

#ifndef CIRSIM_LOCK_TIMER_H
#define CIRSIM_LOCK_TIMER_H

#include "lock_timer_cfg.h"
#include "entity.h"

namespace cirsim {

class SimCounter;

class LockTimer : public Entity {
public:
    explicit LockTimer(const LockTimerCfg &cfg);

    ~LockTimer() override;

protected:
    const LockTimerCfg &lock_timer_cfg_;

};

} // namespace cirsim

#endif //CIRSIM_LOCK_TIMER_H
