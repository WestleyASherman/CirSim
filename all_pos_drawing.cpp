//
// Created by wsherman on 1/20/24.
//

#include "all_pos_drawing.h"

#include <iostream>

#include "application.h"
#include "window.h"

namespace cirsim {

const double AllPosDrawing::GAS_ATOM_RADIUS = 2.0;
const double AllPosDrawing::TWO_PI = 2.0 * M_PI;
const double AllPosDrawing::CLIP_Y_MIN = -10.0;
const double AllPosDrawing::CLIP_Y_MAX = 10.0;

AllPosDrawing::AllPosDrawing(Window &window)
        : PosDrawing(window),
          zero_("0.0"),
          mouse_regions_{},
          mouse_region_(nullptr) {
    auto mouse_motion_fun
            = sigc::mem_fun(*this, &AllPosDrawing::on_mouse_motion);
    signal_motion_notify_event().connect(mouse_motion_fun);
    add_events(Gdk::POINTER_MOTION_MASK);
}

AllPosDrawing::~AllPosDrawing()
= default;

bool AllPosDrawing::on_mouse_motion(GdkEventMotion *motion_event) {
    gdouble mouse_x = motion_event->x;
    gdouble mouse_y = motion_event->y;

    MouseRegion *found_region = nullptr;
    for (MouseRegion &query_region: mouse_regions_) {
        if (query_region.Contains(mouse_x, mouse_y)) {
            found_region = &query_region;
            break;
        }
    }

    if (found_region != mouse_region_) {
        mouse_region_ = found_region;
        const std::string &text = mouse_region_ == nullptr ? "" : mouse_region_->text_;
        set_tooltip_text(text);
    }

    return false;
}

bool AllPosDrawing::on_draw(const Cairo::RefPtr<Cairo::Context> &cr) {
    SimToPix pix = EstablishSimToPix();

    DrawBackground(cr, pix);

    Simulation &simulation = window_.application_.simulation_;

    UpdateMouseOverRegions(pix, simulation);

    DrawLockGrids(cr, pix, simulation);

    return true;
}

void AllPosDrawing::UpdateMouseOverRegions(const SimToPix &pix, const Simulation &simulation) {
    /*
    const std::vector<Cell *> all_cells = simulation.cells_manager_.all_cells_;
    mouse_regions_.clear();
    mouse_regions_.reserve(all_cells.size());
    gdouble cell_y_min = (gdouble) pix.y(0.5);
    gdouble cell_y_max = (gdouble) pix.y(-0.5);
    for (const Cell *cell: all_cells) {
        gdouble cell_x_min = (gdouble) pix.x(cell->partition_min_);
        gdouble cell_x_max = (gdouble) pix.x(cell->partition_max_);
        mouse_regions_.emplace_back(
                cell->id_,
                cell_x_min, cell_x_max,
                cell_y_min, cell_y_max
        );
    }*/
}

void AllPosDrawing::DrawLockGrids(const Cairo::RefPtr<Cairo::Context> &cr,
                                  const SimToPix &pix, const Simulation &simulation) {
    for (const LockGrid &lock_grid : simulation.lock_grids_) {
        DrawLockGrid(cr, pix, lock_grid);
    }
}

void AllPosDrawing::DrawLockGrid(const Cairo::RefPtr<Cairo::Context> &cr,
                                 const SimToPix &pix, const LockGrid &lock_grid) {


}

} // namespace cirsim
