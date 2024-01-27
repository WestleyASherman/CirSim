//
// Created by wsherman on 1/20/24.
//

#ifndef CIRSIM_CONFIGS_H
#define CIRSIM_CONFIGS_H

#include <memory>
#include "config.h"

namespace cirsim {

class Configs {
public:
    static const int UNDEFINED_CONFIG_ID;

    explicit Configs();

    virtual ~Configs();

    static int ParseConfigId(const std::string &text);

    static std::shared_ptr<Config> Create(const std::string &cfg_file_name, int config_id);

    static std::string CreateId(const std::string &base_id, std::size_t index);
};

} // namespace cirsim

#endif //CIRSIM_CONFIGS_H
