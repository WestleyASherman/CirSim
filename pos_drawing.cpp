//
// Created by wsherman on 1/20/24.
//

#include "pos_drawing.h"

namespace cirsim {

PosDrawing::PosDrawing(Window &window)
        : Gtk::DrawingArea(),
          window_(window) {
}

PosDrawing::~PosDrawing()
= default;

SimToPix PosDrawing::EstablishSimToPix() {
    Gtk::Allocation allocation = get_allocation();
    const int width = allocation.get_width();
    const int height = allocation.get_height();
    return {width, height};
}

void PosDrawing::DrawBackground(const Cairo::RefPtr<Cairo::Context> &cr, SimToPix &pix) {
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

} // namespace cirsim
