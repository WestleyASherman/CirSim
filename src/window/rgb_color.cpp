//
// Created by wsherman on 3/10/24.
//

#include <stdexcept>
#include <sstream>
#include <cmath>

#include "rgb_color.h"

namespace cirsim {

const RgbColor RgbColor::BLACK(0.0, 0.0, 0.0);
const RgbColor RgbColor::DARK_GRAY(0.4, 0.4, 0.4);
const RgbColor RgbColor::LIGHT_GRAY(0.6, 0.6, 0.6);
const RgbColor RgbColor::DARK_PURPLE(0.8, 0.0, 0.8);
const RgbColor RgbColor::MAGENTA(1.0, 0.0, 1.0);
const RgbColor RgbColor::LIGHT_PURPLE(1.0, 0.4, 1.0);
const RgbColor RgbColor::DARK_RED(0.8, 0.0, 0.0);
const RgbColor RgbColor::RED(1.0, 0.0, 0.0);
const RgbColor RgbColor::LIGHT_RED(1.0, 0.4, 0.4);
const RgbColor RgbColor::YELLOW(1.0, 1.0, 0.0);
const RgbColor RgbColor::DARK_GREEN(0.0, 0.8, 0.0);
const RgbColor RgbColor::GREEN(0.0, 1.0, 0.0);
const RgbColor RgbColor::LIGHT_GREEN(0.4, 1.0, 0.4);
const RgbColor RgbColor::CYAN(0.0, 1.0, 1.0);
const RgbColor RgbColor::DARK_BLUE(0.0, 0.0, 0.8);
const RgbColor RgbColor::BLUE(0.0, 0.0, 1.0);
const RgbColor RgbColor::LIGHT_BLUE(0.4, 0.4, 1.0);

RgbColor::RgbColor(double red, double green, double blue)
    : red_(red),
      green_(green),
      blue_(blue) {
}

RgbColor::~RgbColor()
= default;

// https://stackoverflow.com/questions/3018313/\
// algorithm-to-convert-rgb-to-hsv-and-hsv-to-rgb-in-range-0-255-for-both
RgbColor RgbColor::FromHsv(double hue, double sat, double val) {
    if (hue < 0.0 || 1.0 < hue || sat < 0.0 || 1.0 < sat || val < 0.0 || 1.0 < val) {
        std::ostringstream oss;
        oss << "HSV out of range: hue=" << hue << " sat=" << sat << " val=" << val;
        throw std::invalid_argument(oss.str());
    }

    hue *= 6.0;
    int hue_index = static_cast<int>(std::floor(hue));
    double hue_frac = hue - hue_index;

    double p = val * (1.0 - sat);
    double q = val * (1.0 - (sat * hue_frac));
    double t = val * (1.0 - (sat * (1.0 - hue_frac)));

    switch (hue_index) {
        case 0:
            return RgbColor(val, t, p);
        case 1:
            return RgbColor(q, val, p);
        case 2:
            return RgbColor(p, val, t);
        case 3:
            return RgbColor(p, q, val);
        case 4:
            return RgbColor(t, p, val);
        case 5:
        default:
            return RgbColor(val, p, q);
    }
}

} // namespace cirsim
