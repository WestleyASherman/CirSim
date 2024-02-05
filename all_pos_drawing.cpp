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
    for (const LockGrid &lock_grid: simulation.lock_grids_) {
        DrawLockGrid(cr, pix, lock_grid);
    }
}

void AllPosDrawing::DrawLockGrid(const Cairo::RefPtr<Cairo::Context> &cr,
                                 const SimToPix &pix, const LockGrid &lock_grid) {
    double grid_min_x = lock_grid.GridMinX().get_d();
    double grid_min_y = lock_grid.GridMinY().get_d();
    double grid_max_x = lock_grid.GridMaxX().get_d();
    double grid_max_y = lock_grid.GridMaxY().get_d();

    cr->set_source_rgb(0.0, 0.0, 0.8);
    for (const LockGridCell &cell: lock_grid.open_cells_) {
        double cell_min_x = cell.cell_min_.x_.get_d();
        double cell_min_y = cell.cell_min_.y_.get_d();
        double cell_max_x = cell.cell_max_.x_.get_d();
        double cell_max_y = cell.cell_max_.y_.get_d();
        FillRectangle(cr, pix,
                      cell_min_x, cell_max_x,
                      cell_min_y, cell_max_y);
    }

    cr->set_source_rgb(0.0, 0.0, 0.4);

    for (const mpf_class &x_boundary: lock_grid.x_boundaries_) {
        double x = x_boundary.get_d();
        DrawLineVrt(cr, pix, x, grid_min_y, grid_max_y);
    }

    for (const mpf_class &y_boundary: lock_grid.y_boundaries_) {
        double y = y_boundary.get_d();
        DrawLineHrz(cr, pix, grid_min_x, grid_max_x, y);
    }
}

void AllPosDrawing::DrawLineHrz(const Cairo::RefPtr<Cairo::Context> &cr, const SimToPix &pix,
                                double x_min, double x_max, double y) {
    DrawLine(cr, pix, x_min, x_max, y, y);
}

void AllPosDrawing::DrawLineVrt(const Cairo::RefPtr<Cairo::Context> &cr, const SimToPix &pix,
                                double x, double y_min, double y_max) {
    DrawLine(cr, pix, x, x, y_min, y_max);
}

void AllPosDrawing::DrawLine(const Cairo::RefPtr<Cairo::Context> &cr, const SimToPix &pix,
                             double x1, double x2, double y1, double y2) {
    cr->move_to(pix.x(x1), pix.y(y1));
    cr->line_to(pix.x(x2), pix.y(y2));
    cr->stroke();
}

void AllPosDrawing::PathRectangle(const Cairo::RefPtr<Cairo::Context> &cr, const SimToPix &pix,
                                  double x_min, double x_max, double y_min, double y_max) {
    double x_min_pix = pix.x(x_min);
    double x_max_pix = pix.x(x_max);
    double y_min_pix = pix.y(y_min);
    double y_max_pix = pix.y(y_max);
    cr->move_to(x_min_pix, y_min_pix);
    cr->line_to(x_min_pix, y_max_pix);
    cr->line_to(x_max_pix, y_max_pix);
    cr->line_to(x_max_pix, y_min_pix);
    cr->close_path();
}

void AllPosDrawing::DrawRectangle(const Cairo::RefPtr<Cairo::Context> &cr, const SimToPix &pix,
                                  double x_min, double x_max, double y_min, double y_max) {
    PathRectangle(cr, pix, x_min, x_max, y_min, y_max);
    cr->stroke();
}

void AllPosDrawing::FillRectangle(const Cairo::RefPtr<Cairo::Context> &cr, const SimToPix &pix,
                                  double x_min, double x_max, double y_min, double y_max) {
    PathRectangle(cr, pix, x_min, x_max, y_min, y_max);
    cr->fill();
}

} // namespace cirsim
