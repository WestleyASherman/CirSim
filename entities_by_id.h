//
// Created by wsherman on 1/21/24.
//

#ifndef CIRSIM_ENTITIES_BY_ID_H
#define CIRSIM_ENTITIES_BY_ID_H

#include <string>
#include <vector>
#include <unordered_map>

#include "usr_msg_error.h"

namespace cirsim {

template<typename T>
class EntitiesById {
public:
    explicit EntitiesById(std::vector<T> entities) {
        entities_by_id_.reserve(entities.size());
        for (T entity: entities) {
            std::pair<std::string, T *> entry{entity.GetId(), &entity};
            bool is_unique = entities_by_id_.insert(entry).second;
            if (!is_unique) {
                std::string msg = "Duplicate ID (" + entity.GetId() + ")";
                throw UsrMsgError(msg);
            }
        }
    }

    virtual ~EntitiesById<T>() = default;

    T *Get(const std::string &entity_id,
           const std::string &requesting_id,
           const std::string &intended_use) {
        auto cell_iter = entities_by_id_.find(entity_id);
        if (cell_iter == entities_by_id_.end()) {
            std::string msg = "Missing entity " + entity_id
                              + " requested by " + requesting_id
                              + " to be used as " + intended_use;
            throw UsrMsgError(msg);
        }
        return cell_iter->second;

    }

protected:
    std::unordered_map<std::string, T *> entities_by_id_;
};

} // namespace cirsim

#endif //CIRSIM_ENTITIES_BY_ID_H
