//
// Created by wsherman on 1/20/24.
//

#include "config.h"

#include <stdexcept>
#include <fstream>

#include "usr_msg_error.h"

namespace cirsim {

const mp_bitcnt_t Config::NUMERIC_PRECISION = 1024; // 128; // 1024

Config::Config(const std::string &filename)
        : description_(),
          random_seed_(2),
          total_iterations_(1024),
          iterations_per_output_row_(64),
          time_step_("1.0"),
          gas_atoms_mass_("1e-4"),
          gas_vel_scale_("1e-2"),
          lock_timers_(),
          cell_dims_(),
          lock_cells_(),
          lock_grids_(),
          cell_atoms_(),
          grid_atoms_(),
          bin_grids_() {

    ReadConfigFile(filename);
}

Config::~Config()
= default;

void Config::ReadConfigFile(const std::string &filename) {
    std::ifstream infile(filename);
    if (!infile.good()) {
        throw UsrMsgError("Unable to open config file (" + filename + ")");
    }
    std::string key, value;
    while (infile >> key >> value) {
        if (!infile.good()) {
            throw UsrMsgError("Error reading config file (" + filename + ")");
        }
        if (key == "description") {
            description_ = value;
        } else if (key == "random_seed") {
            random_seed_ = std::stoul(value);
        } else if (key == "total_iterations") {
            total_iterations_ = ParseSizeInt(value, "total_iterations");
        } else if (key == "iterations_per_output_row") {
            iterations_per_output_row_ = ParseSizeInt(value, "iterations_per_output_row");
        } else if (key == "time_step") {
            time_step_ = ParseMpfClass(value, "time_step");
        } else {
            throw UsrMsgError("Unrecognized key in config file (" + key + ")");
        }
    }
}

std::size_t Config::ParseSizeInt(const std::string &value, const std::string &description) {
    try {
        return std::stoul(value, nullptr, 0);
    }
    catch (std::invalid_argument &e) {
        throw UsrMsgError("Unable to parse '" + description + "' (" + value + ")");
    }
}

mpf_class Config::ParseMpfClass(const std::string &value, const std::string &description) {
    try {
        return mpf_class(value);
    }
    catch (std::invalid_argument &e) {
        throw UsrMsgError("Unable to parse '" + description + "' (" + value + ")");
    }
}

} // namespace cirsim
