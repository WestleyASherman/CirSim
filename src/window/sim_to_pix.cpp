//
// Created by wsherman on 1/21/24.
//

#include "sim_to_pix.h"

namespace cirsim {

const double SimToPix::X_MIN = -0.5;
const double SimToPix::X_MAX = 0.5;
const double SimToPix::Y_MIN = -0.5;
const double SimToPix::Y_MAX = 0.5;
const double SimToPix::SHRINK = 0.99;

SimToPix::SimToPix(int width, int height)
    : SimToPix(width, height, SHRINK) {
}

SimToPix::SimToPix(int width, int height, double shrink)
    : SimToPix(width, height, shrink, shrink) {
}

SimToPix::SimToPix(int width, int height, double shrink_x, double shrink_y) {
    if (height <= width) {
        // Expand to fill height, if height smaller (or equal)
        origin_x_ = 0.5 / shrink_x * static_cast<double>(width) / static_cast<double>(height);
        origin_y_ = 1.0 - 0.5 / shrink_y;
        scale_x_ = shrink_x * static_cast<double>(height);
        scale_y_ = shrink_y * static_cast<double>(height);
    } else {
        // expand to fill width, if height smaller
        origin_x_ = 0.5 / shrink_x;
        origin_y_ = 0.5 / shrink_y * (2.0 - static_cast<double>(height) / static_cast<double>(width));
        scale_x_ = shrink_x * static_cast<double>(width);
        scale_y_ = shrink_y * static_cast<double>(width);
    }
}

SimToPix::~SimToPix()
= default;

double SimToPix::x(const long double& sim_x) const {
    return scale_x_ * (static_cast<double>(sim_x) + origin_x_);
}

double SimToPix::y(const long double& sim_y) const {
    return scale_y_ * (1.0 - (static_cast<double>(sim_y) + origin_y_));
}

} // namespace cirsim
