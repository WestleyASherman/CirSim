//
// Created by wsherman on 1/20/24.
//

#ifndef CIRSIM_MOUSE_REGION_H
#define CIRSIM_MOUSE_REGION_H

#include <glib.h>

#include <string>

namespace cirsim {

class MouseRegion {
public:
    explicit MouseRegion(std::string text,
                         gdouble x_min, gdouble x_max,
                         gdouble y_min, gdouble y_max);

    virtual ~MouseRegion();

    [[nodiscard]] bool Contains(gdouble x, gdouble y) const;

    const std::string text_;

protected:
    gdouble x_min_;
    gdouble x_max_;
    gdouble y_min_;
    gdouble y_max_;
};

} // namespace cirsim

#endif //CIRSIM_MOUSE_REGION_H
