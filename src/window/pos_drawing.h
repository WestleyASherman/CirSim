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
    explicit PosDrawing(Window& window);

    ~PosDrawing() override;

protected:
    SimToPix EstablishSimToPix() const;

    static void DrawBackground(const Cairo::RefPtr<Cairo::Context>& cr,
                               const SimToPix& pix);

    static void DrawLineHrz(const Cairo::RefPtr<Cairo::Context>& cr, const SimToPix& pix,
                            double x_min, double x_max, double y);

    static void DrawLineVrt(const Cairo::RefPtr<Cairo::Context>& cr, const SimToPix& pix,
                            double x, double y_min, double y_max);

    static void DrawLine(const Cairo::RefPtr<Cairo::Context>& cr, const SimToPix& pix,
                         double x1, double x2, double y1, double y2);

    static void PathRectangle(const Cairo::RefPtr<Cairo::Context>& cr, const SimToPix& pix,
                              double x_min, double x_max, double y_min, double y_max);

    static void DrawRectangle(const Cairo::RefPtr<Cairo::Context>& cr, const SimToPix& pix,
                              double x_min, double x_max, double y_min, double y_max);

    static void FillRectangle(const Cairo::RefPtr<Cairo::Context>& cr, const SimToPix& pix,
                              double x_min, double x_max, double y_min, double y_max);

    static void PathDot(const Cairo::RefPtr<Cairo::Context>& cr, const SimToPix& pix,
                        double x_cen, double y_cen, double radius_pix);

    static void DrawDot(const Cairo::RefPtr<Cairo::Context>& cr, const SimToPix& pix,
                        double x_cen, double y_cen, double radius_pix);

    static void FillDot(const Cairo::RefPtr<Cairo::Context>& cr, const SimToPix& pix,
                        double x_cen, double y_cen, double radius_pix);

    Window& window_;
};

} // namespace cirsim

#endif //CIRSIM_POS_DRAWING_H
