//
// Created by wsherman on 1/20/24.
//

#ifndef CIRSIM_ALL_POS_DRAWING_H
#define CIRSIM_ALL_POS_DRAWING_H

#include "simulation.h"
#include "pos_drawing.h"
#include "mouse_region.h"

namespace cirsim {

class AllPosDrawing : public PosDrawing {
public:
    explicit AllPosDrawing(Window &window);

    ~AllPosDrawing() override;

    bool on_mouse_motion(GdkEventMotion *motion_event);

protected:
    static const double GAS_ATOM_RADIUS;
    static const double TWO_PI;
    static const double CLIP_Y_MIN;
    static const double CLIP_Y_MAX;

    bool on_draw(const Cairo::RefPtr<Cairo::Context> &cr) override;

    void UpdateMouseOverRegions(const SimToPix &pix, const Simulation &simulation);

    static void DrawLockGrids(const Cairo::RefPtr<Cairo::Context> &cr,
                              const SimToPix &pix, const Simulation &simulation);

    static void DrawLockGrid(const Cairo::RefPtr<Cairo::Context> &cr,
                             const SimToPix &pix, const LockGrid &lock_grid);

    const mpf_class zero_;
    std::vector<MouseRegion> mouse_regions_;
    MouseRegion *mouse_region_;
};

} // namespace cirsim

#endif //CIRSIM_ALL_POS_DRAWING_H
