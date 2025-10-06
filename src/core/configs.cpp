//
// Created by wsherman on 1/20/24.
//

#include "configs.h"

#include <sstream>

#include "usr_msg_error.h"
#include "initial_configs.h"

namespace cirsim {
const int Configs::UNDEFINED_CONFIG_ID = -1;

Configs::Configs() = default;

Configs::~Configs() = default;

int Configs::ParseConfigId(const std::string& config_id_text) {
    try {
        return std::stoi(config_id_text, nullptr, 0);
    } catch (std::invalid_argument& e) {
        throw UsrMsgError("Unable to parse config ID (" + config_id_text + ")");
    }
}

std::unique_ptr<Config> Configs::Create(const std::string& cfg_file_name, int config_id) {
    if (config_id == UNDEFINED_CONFIG_ID) {
        config_id = 2;
    }
    switch (config_id) {
        case 0:
            return InitialConfigs::Create0(cfg_file_name);
        case 1:
            return InitialConfigs::Create1(cfg_file_name);
        case 2:
            return InitialConfigs::Create2(cfg_file_name);
        default:
            std::stringstream ss;
            ss << "Unrecognised config ID: " << config_id;
            throw std::invalid_argument(ss.str());
    }
}

std::string Configs::CreateId(const std::string& base_id, std::size_t index) {
    std::ostringstream oss;
    oss << base_id << index;
    return oss.str();
}

} // namespace cirsim
