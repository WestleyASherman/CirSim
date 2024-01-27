//
// Created by wsherman on 1/20/24.
//

#ifndef CIRSIM_POS_DRAWING_H
#define CIRSIM_POS_DRAWING_H

#include <cairomm/refptr.h>
#include <cairomm/context.h>
#include <gtkmm/drawingarea.h>

#include "sim_to_pix.h"

namespace cirsim {

class Window;

class PosDrawing : public Gtk::DrawingArea {
public:
    explicit PosDrawing(Window &window);

    ~PosDrawing() override;

protected:
    SimToPix EstablishSimToPix();

    static void DrawBackground(const Cairo::RefPtr<Cairo::Context> &cr, SimToPix &pix);

    Window &window_;
};

} // namespace cirsim

#endif //CIRSIM_POS_DRAWING_H
