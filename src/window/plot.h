//
// Created by wsherman on 3/9/24.
//

#ifndef CIRSIM_PLOT_H
#define CIRSIM_PLOT_H

#include "pos_drawing.h"

namespace cirsim {

class Plot : public PosDrawing {
public:
    explicit Plot(Window& window);

    ~Plot() override;

    virtual std::string GetName() const = 0;

    static std::string CreateName(const std::string& base_name,
                                  const std::string& name_suffix);

};

} // namespace cirsim

#endif //CIRSIM_PLOT_H
