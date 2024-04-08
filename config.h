//
// Created by wsherman on 1/20/24.
//

#ifndef CIRSIM_CONFIG_H
#define CIRSIM_CONFIG_H

#include <string>
#include <gmpxx.h>
#include "cell_dim_cfg.h"
#include "lock_cell_cfg.h"
#include "lock_timer_cfg.h"
#include "lock_grid_cfg.h"
#include "cell_atom_cfg.h"
#include "grid_atom_cfg.h"
#include "bin_grid_cfg.h"

namespace cirsim {

class Config {
public:
    static const mp_bitcnt_t NUMERIC_PRECISION;

    explicit Config(const std::string &cfg_file_name);

    virtual ~Config();

    std::string description_;
    unsigned long random_seed_;
    std::size_t total_iterations_;
    std::size_t iterations_per_output_row_;
    mpf_class time_step_;
    std::string gas_atoms_mass_;
    std::string gas_vel_scale_;
    std::vector<LockTimerCfg> lock_timers_;
    std::vector<CellDimCfg> cell_dims_;
    std::vector<LockCellCfg> lock_cells_;
    std::vector<LockGridCfg> lock_grids_;
    std::vector<CellAtomCfg> cell_atoms_;
    std::vector<GridAtomCfg> grid_atoms_;
    std::vector<BinGridCfg> bin_grids_;

protected:
    void ReadConfigFile(const std::string &cfg_file_name);

    static std::size_t ParseSizeInt(const std::string &str, const std::string &desc);

    static mpf_class ParseMpfClass(const std::string &str, const std::string &desc);
};

} // namespace cirsim

#endif //CIRSIM_CONFIG_H
