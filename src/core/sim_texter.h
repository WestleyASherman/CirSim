//
// Created by wsherman on 1/20/24.
//

#ifndef CIRSIM_SIM_TEXTER_H
#define CIRSIM_SIM_TEXTER_H

#include <string>

namespace cirsim {

class Simulation;

class SimTexter {
public:
    explicit SimTexter(Simulation& sim);

    virtual ~SimTexter();

    [[nodiscard]] std::string Text() const;

protected:
    Simulation& sim_;
};

} // namespace cirsim

#endif //CIRSIM_SIM_TEXTER_H
