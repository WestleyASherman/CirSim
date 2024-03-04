#include <gmpxx.h>
#include <gtkmm/main.h>

#include <iostream>

#include "usr_msg_error.h"
#include "config.h"
#include "configs.h"
#include "application.h"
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

        Glib::RefPtr<cirsim::Application> application
                = cirsim::Application::create(cfg_file_name, config_id);

        return application->run();
    }
    catch (cirsim::UsrMsgError &e) {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }
}
