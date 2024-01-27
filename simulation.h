//
// Created by wsherman on 1/20/24.
//

#ifndef CIRSIM_SIMULATION_H
#define CIRSIM_SIMULATION_H

#include <gmpxx.h>

#include <memory>
#include <string>
#include <random>

#include "config.h"
#include "sim_mover.h"
#include "sim_counter.h"
#include "sim_texter.h"
#include "cell_dim.h"

namespace cirsim {

class Simulation {
public:
    explicit Simulation(const std::shared_ptr<Config> &cfg);

    virtual ~Simulation();

    // description

    [[nodiscard]] std::string GetDescription() const;

    // energy

    [[nodiscard]] mpf_class total_energy();

    // simulation dynamics

    void DoTimeStep();

    // text

    [[nodiscard]] std::string Text() const;

    // output

    static std::string OutputHeader();

    std::string OutputRow();

    // Config (simulation entities have references to this local copy)
    const Config cfg_;
    // iteration
    std::size_t iteration_;
    // randomness
    unsigned long random_seed_;
    std::default_random_engine random_engine_;
    // cell dimensions
    std::vector<CellDim> cell_dims_;


    // composition
    const SimMover mover_;
    const SimCounter counter_;
    const SimTexter texter_;

protected:
    void CreateCellDims();


    // constants
    const mpf_class neg_one_;
    const mpf_class zero_;
    const mpf_class half_;
    const mpf_class one_;
    const mpf_class two_;
    // simulation params
    mpf_class time_step_;
    std::normal_distribution<long double> vel_dist_;
    // energy
    mpf_class total_energy_;

};

} // namespace cirsim

#endif //CIRSIM_SIMULATION_H
