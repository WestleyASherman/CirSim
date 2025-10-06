//
// Created by wsherman on 1/20/24.
//

#ifndef CIRSIM_INITIAL_CONFIGS_H
#define CIRSIM_INITIAL_CONFIGS_H

#include <memory>

#include "config.h"

namespace cirsim {

class InitialConfigs {
public:
    static std::unique_ptr<Config> Create0(const std::string& cfg_file_name);

    static std::unique_ptr<Config> Create1(const std::string& cfg_file_name);

    static std::unique_ptr<Config> Create2(const std::string& cfg_file_name);
};

} // namespace cirsim

#endif //CIRSIM_INITIAL_CONFIGS_H
