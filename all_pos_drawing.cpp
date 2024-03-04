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

    DrawLockCells(cr, pix, simulation);

    DrawLockGrids(cr, pix, simulation);

    DrawCellAtoms(cr, pix, simulation);

    DrawGridAtoms(cr, pix, simulation);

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

void AllPosDrawing::DrawLockCells(const Cairo::RefPtr<Cairo::Context> &cr,
                                  const SimToPix &pix, const Simulation &simulation) {
    for (const LockCell &lock_cell: simulation.lock_cells_) {
        DrawLockCell(cr, pix, lock_cell);
    }
}

void AllPosDrawing::DrawLockCell(const Cairo::RefPtr<Cairo::Context> &cr,
                                 const SimToPix &pix, const LockCell &lock_cell) {

    VecDbl rev_inner_vertex(lock_cell.rev_inner_vertex_);
    VecDbl rev_outer_vertex(lock_cell.rev_outer_vertex_);
    VecDbl fwd_inner_vertex(lock_cell.fwd_inner_vertex_);
    VecDbl fwd_outer_vertex(lock_cell.fwd_outer_vertex_);
    VecDbl cell_inner_midpoint(lock_cell.cell_inner_midpoint_);
    VecDbl cell_outer_midpoint(lock_cell.cell_outer_midpoint_);
    VecDbl piston_top(lock_cell.GetPistonTop());
    VecDbl piston_inner_end(lock_cell.GetPistonInnerEnd());
    VecDbl piston_outer_end(lock_cell.GetPistonOuterEnd());

    // center line
    cr->set_source_rgb(0.2, 0.2, 0.2);
    DrawLine(cr, pix,
             cell_inner_midpoint.x(),
             cell_outer_midpoint.x(),
             cell_inner_midpoint.y(),
             cell_outer_midpoint.y());

    // wall color
    cr->set_source_rgb(0.0, 0.4, 0.4);

    // rev wall
    DrawLine(cr, pix,
             rev_inner_vertex.x(),
             rev_outer_vertex.x(),
             rev_inner_vertex.y(),
             rev_outer_vertex.y());

    // fwd wall
    DrawLine(cr, pix,
             fwd_inner_vertex.x(),
             fwd_outer_vertex.x(),
             fwd_inner_vertex.y(),
             fwd_outer_vertex.y());

    // inner wall
    DrawLine(cr, pix,
             rev_inner_vertex.x(),
             fwd_inner_vertex.x(),
             rev_inner_vertex.y(),
             fwd_inner_vertex.y());

    if (lock_cell.IsCellLocked()) {
        cr->set_source_rgb(1.0, 0.5, 0.0);
    }

    // outer wall
    DrawLine(cr, pix,
             rev_outer_vertex.x(),
             fwd_outer_vertex.x(),
             rev_outer_vertex.y(),
             fwd_outer_vertex.y());

    // piston top
    cr->set_source_rgb(0.0, 1.0, 0.0);
    DrawLine(cr, pix,
             piston_top.x(),
             piston_outer_end.x(),
             piston_top.y(),
             piston_outer_end.y());

    // piston rod
    cr->set_source_rgb(1.0, 1.0, 0.0);
    DrawLine(cr, pix,
             piston_inner_end.x(),
             piston_outer_end.x(),
             piston_inner_end.y(),
             piston_outer_end.y());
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
        double cell_min_x = cell.cell_min_.x().get_d();
        double cell_min_y = cell.cell_min_.y().get_d();
        double cell_max_x = cell.cell_max_.x().get_d();
        double cell_max_y = cell.cell_max_.y().get_d();
        FillRectangle(cr, pix,
                      cell_min_x, cell_max_x,
                      cell_min_y, cell_max_y);
    }

    if (lock_grid.IsLocked()) {
        cr->set_source_rgb(1.0, 0.5, 0.0);
    } else {
        cr->set_source_rgb(0.0, 0.0, 0.4);
    }

    for (const mpf_class &x_boundary: lock_grid.x_boundaries_) {
        double x = x_boundary.get_d();
        DrawLineVrt(cr, pix, x, grid_min_y, grid_max_y);
    }

    for (const mpf_class &y_boundary: lock_grid.y_boundaries_) {
        double y = y_boundary.get_d();
        DrawLineHrz(cr, pix, grid_min_x, grid_max_x, y);
    }
}

void AllPosDrawing::DrawCellAtoms(const Cairo::RefPtr<Cairo::Context> &cr,
                                  const SimToPix &pix, const Simulation &simulation) {
    for (const CellAtom &cell_atom: simulation.cell_atoms_) {
        const LockCell &lock_cell = simulation.lock_cells_[cell_atom.cell_index_];
        DrawCellAtom(cr, pix, cell_atom, lock_cell);
    }
}

void AllPosDrawing::DrawCellAtom(const Cairo::RefPtr<Cairo::Context> &cr,
                                 const SimToPix &pix, const CellAtom &cell_atom,
                                 const LockCell &lock_cell) {
    VecDbl atom_point(lock_cell.GetAtomPoint(cell_atom.pos_));

    // outer outline
    cr->set_source_rgb(0.2, 1.0, 0.0);
    DrawDot(cr, pix, atom_point.x(), atom_point.y(), 3.0);

    // inner outline
    cr->set_source_rgb(1.0, 1.0, 0.0);
    DrawDot(cr, pix, atom_point.x(), atom_point.y(), 2.0);

    // point
    cr->set_source_rgb(1.0, 0.0, 0.0);
    DrawDot(cr, pix, atom_point.x(), atom_point.y(), 1.0);
}

void AllPosDrawing::DrawGridAtoms(const Cairo::RefPtr<Cairo::Context> &cr,
                                  const SimToPix &pix, const Simulation &simulation) {
    for (const GridAtom &grid_atom: simulation.grid_atoms_) {
        DrawGridAtom(cr, pix, grid_atom);
    }
}

void AllPosDrawing::DrawGridAtom(const Cairo::RefPtr<Cairo::Context> &cr,
                                 const SimToPix &pix, const GridAtom &grid_atom) {
    if (grid_atom.grid_cell_ != nullptr) {
        const LockGridCell &grid_cell = *(grid_atom.grid_cell_);
        const VecDbl cell_min(grid_cell.cell_min_);
        const VecDbl cell_max(grid_cell.cell_max_);
        cr->set_source_rgb(0.0, 0.2, 1.0);
        FillRectangle(
                cr, pix,
                cell_min.x(), cell_max.x(),
                cell_min.y(), cell_max.y()
        );
    }
    VecDbl pos(grid_atom.pos_);
    cr->set_source_rgb(1.0, 0.0, 0.0);
    FillDot(cr, pix, pos.x(), pos.y(), 1.0);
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

void AllPosDrawing::PathDot(const Cairo::RefPtr<Cairo::Context> &cr, const SimToPix &pix,
                            double x_cen, double y_cen, double radius_pix) {
    cr->begin_new_path();
    cr->arc(pix.x(x_cen), pix.y(y_cen),
            radius_pix, 0.0, 2 * M_PI);
    cr->close_path();
}

void AllPosDrawing::DrawDot(const Cairo::RefPtr<Cairo::Context> &cr, const SimToPix &pix,
                            double x_cen, double y_cen, double radius_pix) {
    PathDot(cr, pix, x_cen, y_cen, radius_pix);
    cr->stroke();
}

void AllPosDrawing::FillDot(const Cairo::RefPtr<Cairo::Context> &cr, const SimToPix &pix,
                            double x_cen, double y_cen, double radius_pix) {
    PathDot(cr, pix, x_cen, y_cen, radius_pix);
    cr->fill();
}

} // namespace cirsim
