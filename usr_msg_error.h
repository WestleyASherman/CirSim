//
// Created by wsherman on 1/15/24.
//

#ifndef CIRSIM_USR_MSG_ERROR_H
#define CIRSIM_USR_MSG_ERROR_H

#include <stdexcept>

namespace cirsim {

class UsrMsgError : public std::runtime_error {
public:
    explicit UsrMsgError(const std::string &msg);

    ~UsrMsgError() override;

};

}

#endif //CIRSIM_USR_MSG_ERROR_H
