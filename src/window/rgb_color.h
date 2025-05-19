//
// Created by wsherman on 3/10/24.
//

#ifndef CIRSIM_RGB_COLOR_H
#define CIRSIM_RGB_COLOR_H

#include <vector>

namespace cirsim {

class RgbColor {
public:
    static const RgbColor BLACK;
    static const RgbColor DARK_GRAY;
    static const RgbColor LIGHT_GRAY;
    static const RgbColor DARK_PURPLE;
    static const RgbColor MAGENTA;
    static const RgbColor LIGHT_PURPLE;
    static const RgbColor DARK_RED;
    static const RgbColor RED;
    static const RgbColor LIGHT_RED;
    static const RgbColor YELLOW;
    static const RgbColor DARK_GREEN;
    static const RgbColor GREEN;
    static const RgbColor LIGHT_GREEN;
    static const RgbColor CYAN;
    static const RgbColor DARK_BLUE;
    static const RgbColor BLUE;
    static const RgbColor LIGHT_BLUE;

    explicit RgbColor(double red, double green, double blue);

    virtual ~RgbColor();

    static RgbColor FromHsv(double hue, double sat, double val);

    const double red_;
    const double green_;
    const double blue_;
};

} // namespace cirsim

#endif //CIRSIM_RGB_COLOR_H
