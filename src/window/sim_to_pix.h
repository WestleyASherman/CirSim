//
// Created by wsherman on 1/21/24.
//

#ifndef CIRSIM_SIM_TO_PIX_H
#define CIRSIM_SIM_TO_PIX_H

#include <gtkmm/drawingarea.h>

namespace cirsim {

class SimToPix {
public:
    static const double X_MIN;
    static const double X_MAX;
    static const double Y_MIN;
    static const double Y_MAX;
    static const double SHRINK;

    SimToPix(int width, int height);

    SimToPix(int width, int height, double shrink);

    SimToPix(int width, int height, double shrink_x, double shrink_y);

    virtual ~SimToPix();

    [[nodiscard]] double x(const long double &sim_x) const;

    [[nodiscard]] double y(const long double &sim_y) const;

protected:
    double origin_x_;
    double origin_y_;
    double scale_x_;
    double scale_y_;
};

} // namespace cirsim

#endif //CIRSIM_SIM_TO_PIX_H
