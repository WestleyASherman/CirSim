
#include <gmpxx.h>

#include <iostream>
#include <memory>

#include "usr_msg_error.h"
#include "config.h"
#include "configs.h"
#include "simulation.h"
#include "mpf_const.h"

int main(int argc, char *argv[]) {

    if (argc < 2 || 3 < argc) {
        std::cerr << "Usage: $ " << argv[0] << " config.txt [config_id]" << std::endl;
        std::exit(EXIT_FAILURE);
    }
    try {
        std::string cfg_file_name(argv[1]);
        int config_id = argc > 2
                        ? cirsim::Configs::ParseConfigId(argv[2])
                        : cirsim::Configs::UNDEFINED_CONFIG_ID;

        mpf_set_default_prec(cirsim::Config::NUMERIC_PRECISION);
        cirsim::MpfConst::init();

        cirsim::Simulation simulation(cfg_file_name, config_id);

        const std::size_t total_iterations = simulation.GetTotalIterations();
        const std::size_t iterations_per_output_row = simulation.GetIterationsPerOutputRow();

        std::cout << cirsim::Simulation::OutputHeader() << std::endl;
        for (std::size_t iteration = 0;
             total_iterations == 0 || iteration < total_iterations;
             ++iteration) {
            if (iteration % iterations_per_output_row == 0) {
                std::cout << simulation.OutputRow() << std::endl;
            }
            simulation.DoTimeStep();
        }
        std::cout << simulation.OutputRow() << std::endl;

    } catch (cirsim::UsrMsgError &e) {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
