//
// Created by wsherman on 1/15/24.
//

#include "usr_msg_error.h"

namespace cirsim {

UsrMsgError::UsrMsgError(const std::string& message)
        : std::runtime_error(message) {
}

UsrMsgError::~UsrMsgError()
= default;

}
