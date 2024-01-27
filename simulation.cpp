//
// Created by wsherman on 1/20/24.
//

#include "simulation.h"

#include <iomanip>
#include <sstream>

#include "usr_msg_error.h"
#include "mpf_util.h"
#include "entities_by_id.h"

namespace cirsim {

Simulation::Simulation(const Config &cfg)
        : cfg_(cfg),
          description_(cfg->description_),
        // iteration
          iteration_(0L),
        // randomness
          random_seed_(cfg_.random_seed_),
          random_engine_(random_seed_),
        // composition
          mover_(*this),
          counter_(*this),
          texter_(*this),
        // constants
          neg_one_("-1.0"),
          zero_("0.0"),
          half_("0.5"),
          one_("1.0"),
          two_("2.0"),
        // simulation params
          time_step_(cfg_.time_step_),
          vel_dist_(0.0L, 1.0L),
        // energy
          total_energy_(neg_one_) {
    CreateCellDims();
    EntitiesById cell_dims_by_id(cell_dims_);

}

Simulation::~Simulation()
= default;

std::string Simulation::GetDescription() const {
    return cfg_.description_;
}

mpf_class Simulation::total_energy() {
    if (total_energy_ < zero_) {
        total_energy_ = zero_;
        /*
        for (Atom *atom: all_atoms_) {
            total_energy_ += atom->kin();
        }*/
    }
    return total_energy_;
}

void Simulation::DoTimeStep() {
    total_energy_ = neg_one_;

    mpf_class time_remaining = time_step_;
    while (time_remaining > zero_) {
        mover_.FindAndApplyNextCollision(time_remaining);
    }

    counter_.CountTimeStep();
}

std::string Simulation::Text() const {
    return texter_.Text();
}

std::string Simulation::OutputHeader() {
    return "#iteration\ttotal_energy";
}

std::string Simulation::OutputRow() {
    std::stringstream ss;
    ss << iteration_
       << '\t' << std::setprecision(16) << total_energy();
    return ss.str();
}

void Simulation::CreateCellDims() {
    cell_dims_.reserve(cfg_.cell_dims_.size());
    for (const CellDimCfg &cell_dim_cfg : cfg_.cell_dims_) {
        cell_dims_.emplace_back(cell_dim_cfg);
    }
}

} // namespace cirsim
