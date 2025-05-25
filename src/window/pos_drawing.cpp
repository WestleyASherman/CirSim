//
// Created by wsherman on 1/20/24.
//

#include "pos_drawing.h"

namespace cirsim {

PosDrawing::PosDrawing(Window& window)
    : Gtk::DrawingArea(),
      window_(window) {
}

PosDrawing::~PosDrawing()
= default;

SimToPix PosDrawing::EstablishSimToPix() const {
    Gtk::Allocation allocation = get_allocation();
    const int width = allocation.get_width();
    const int height = allocation.get_height();
    return {width, height};
}

void PosDrawing::DrawBackground(const Cairo::RefPtr<Cairo::Context>& cr,
                                const SimToPix& pix) {
    cr->set_line_width(1.0);

    // black background

    cr->set_source_rgb(0.0, 0.0, 0.0);
    cr->paint();

    // outer enclosing gray box

    cr->set_source_rgb(0.2, 0.2, 0.2);
    cr->move_to(pix.x(-0.5), pix.y(-0.5));
    cr->line_to(pix.x(0.5), pix.y(-0.5));
    cr->line_to(pix.x(0.5), pix.y(0.5));
    cr->line_to(pix.x(-0.5), pix.y(0.5));
    cr->close_path();
    cr->stroke();

    // enclosing gray circle

    double pix_r = pix.x(0.5) - pix.x(0.0);
    cr->arc(pix.x(0.0), pix.y(0.0),
            pix_r, 0.0, 2.0 * M_PI);
    cr->stroke();

}

void PosDrawing::DrawLineHrz(const Cairo::RefPtr<Cairo::Context>& cr, const SimToPix& pix,
                             double x_min, double x_max, double y) {
    DrawLine(cr, pix, x_min, x_max, y, y);
}

void PosDrawing::DrawLineVrt(const Cairo::RefPtr<Cairo::Context>& cr, const SimToPix& pix,
                             double x, double y_min, double y_max) {
    DrawLine(cr, pix, x, x, y_min, y_max);
}

void PosDrawing::DrawLine(const Cairo::RefPtr<Cairo::Context>& cr, const SimToPix& pix,
                          double x1, double x2, double y1, double y2) {
    cr->move_to(pix.x(x1), pix.y(y1));
    cr->line_to(pix.x(x2), pix.y(y2));
    cr->stroke();
}

void PosDrawing::PathRectangle(const Cairo::RefPtr<Cairo::Context>& cr, const SimToPix& pix,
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

void PosDrawing::DrawRectangle(const Cairo::RefPtr<Cairo::Context>& cr, const SimToPix& pix,
                               double x_min, double x_max, double y_min, double y_max) {
    PathRectangle(cr, pix, x_min, x_max, y_min, y_max);
    cr->stroke();
}

void PosDrawing::FillRectangle(const Cairo::RefPtr<Cairo::Context>& cr, const SimToPix& pix,
                               double x_min, double x_max, double y_min, double y_max) {
    PathRectangle(cr, pix, x_min, x_max, y_min, y_max);
    cr->fill();
}

void PosDrawing::PathDot(const Cairo::RefPtr<Cairo::Context>& cr, const SimToPix& pix,
                         double x_cen, double y_cen, double radius_pix) {
    cr->begin_new_path();
    cr->arc(pix.x(x_cen), pix.y(y_cen),
            radius_pix, 0.0, 2 * M_PI);
    cr->close_path();
}

void PosDrawing::DrawDot(const Cairo::RefPtr<Cairo::Context>& cr, const SimToPix& pix,
                         double x_cen, double y_cen, double radius_pix) {
    PathDot(cr, pix, x_cen, y_cen, radius_pix);
    cr->stroke();
}

void PosDrawing::FillDot(const Cairo::RefPtr<Cairo::Context>& cr, const SimToPix& pix,
                         double x_cen, double y_cen, double radius_pix) {
    PathDot(cr, pix, x_cen, y_cen, radius_pix);
    cr->fill();
}

} // namespace cirsim
