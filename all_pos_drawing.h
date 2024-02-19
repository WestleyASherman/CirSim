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

    static void DrawLockCells(const Cairo::RefPtr<Cairo::Context> &cr,
                              const SimToPix &pix, const Simulation &simulation);

    static void DrawLockCell(const Cairo::RefPtr<Cairo::Context> &cr,
                             const SimToPix &pix, const LockCell &lock_cell);

    static void DrawLockGrids(const Cairo::RefPtr<Cairo::Context> &cr,
                              const SimToPix &pix, const Simulation &simulation);

    static void DrawLockGrid(const Cairo::RefPtr<Cairo::Context> &cr,
                             const SimToPix &pix, const LockGrid &lock_grid);

    static void DrawCellAtoms(const Cairo::RefPtr<Cairo::Context> &cr,
                              const SimToPix &pix, const Simulation &simulation);

    static void DrawCellAtom(const Cairo::RefPtr<Cairo::Context> &cr,
                             const SimToPix &pix, const CellAtom &cell_atom,
                             const LockCell &lock_cell);

    static void DrawGridAtoms(const Cairo::RefPtr<Cairo::Context> &cr,
                              const SimToPix &pix, const Simulation &simulation);

    static void DrawGridAtom(const Cairo::RefPtr<Cairo::Context> &cr,
                             const SimToPix &pix, const GridAtom &grid_atom);

    static void DrawLineHrz(const Cairo::RefPtr<Cairo::Context> &cr, const SimToPix &pix,
                            double x_min, double x_max, double y);

    static void DrawLineVrt(const Cairo::RefPtr<Cairo::Context> &cr, const SimToPix &pix,
                            double x, double y_min, double y_max);

    static void DrawLine(const Cairo::RefPtr<Cairo::Context> &cr, const SimToPix &pix,
                         double x1, double x2, double y1, double y2);

    static void PathRectangle(const Cairo::RefPtr<Cairo::Context> &cr, const SimToPix &pix,
                              double x_min, double x_max, double y_min, double y_max);

    static void DrawRectangle(const Cairo::RefPtr<Cairo::Context> &cr, const SimToPix &pix,
                              double x_min, double x_max, double y_min, double y_max);

    static void FillRectangle(const Cairo::RefPtr<Cairo::Context> &cr, const SimToPix &pix,
                              double x_min, double x_max, double y_min, double y_max);

    static void PathDot(const Cairo::RefPtr<Cairo::Context> &cr, const SimToPix &pix,
                        double x_cen, double y_cen, double radius_pix);

    static void DrawDot(const Cairo::RefPtr<Cairo::Context> &cr, const SimToPix &pix,
                        double x_cen, double y_cen, double radius_pix);

    static void FillDot(const Cairo::RefPtr<Cairo::Context> &cr, const SimToPix &pix,
                        double x_cen, double y_cen, double radius_pix);

    const mpf_class zero_;
    std::vector<MouseRegion> mouse_regions_;
    MouseRegion *mouse_region_;
};

} // namespace cirsim

#endif //CIRSIM_ALL_POS_DRAWING_H
