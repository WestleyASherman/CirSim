//
// Created by wsherman on 1/20/24.
//

#ifndef CIRSIM_WINDOW_H
#define CIRSIM_WINDOW_H

#include <gtkmm/applicationwindow.h>
#include <stack>
#include <gtkmm/box.h>
#include <gtkmm/grid.h>
#include <gtkmm/button.h>
#include <gtkmm/comboboxtext.h>
#include <gtkmm/notebook.h>
#include <gtkmm/textview.h>
#include <gtkmm/scrolledwindow.h>
#include <gtkmm/filechooserdialog.h>
#include <gtkmm/filechooser.h>

#include "../core/simulation.h"
#include "all_pos_drawing.h"
#include "grid_count_plot.h"
//#include "trace_plot.h"
//#include "hist_plot.h"
//#include "seq_plot.h"

namespace cirsim {

class Application;

class Window : public Gtk::ApplicationWindow {
public:
    explicit Window(Application &application);

    ~Window() override;

    void DrawSimulation();

    int NotebookPageCount();

    int NotebookGetCurrentPage();

    void NotebookSetPage(int page_number);

    Glib::ustring NotebookPageLabel(int page_number);

    Application &application_;

protected:

    void add(Widget &widget) final;

    void OnSimulationChanged();

    void UpdateTextView();

    bool OnIdleSingleStep();

    bool OnIdleKeepStepping();

    void ClearIdleSteps();

    void OnStepClicked();

    void OnStartClicked();

    void OnStopClicked();

    //Member widgets:
    Gtk::Box all_box_;
    Gtk::Notebook main_notebook_;
    Gtk::ScrolledWindow scrolled_window_;
    Gtk::TextView text_view_;
    Gtk::Box control_box_;
    Gtk::Button step_button_;
    Gtk::ComboBoxText steps_combobox_;
    Gtk::Button start_button_;
    Gtk::Button stop_button_;
    Gtk::Button quit_button_;
    //Gtk::Button save_button_;
    //Gtk::Button load_button_;
    Gtk::Label iteration_label_;
    Gtk::Label energy_label_;
    // idle connection (iterator)
    std::stack<sigc::connection> idle_connections_;
    AllPosDrawing all_pos_drawing_;
    std::vector<std::shared_ptr<GridCountPlot>> grid_count_plots_;
    //std::vector<std::shared_ptr<TracePlot>> trace_plots_;
    //std::vector<std::shared_ptr<SeqPlot>> seq_plots_;
    //std::vector<std::shared_ptr<HistPlot>> hist_plots_;
    const std::size_t iterations_per_display_;
    std::size_t remaining_steps_;
};

} // namespace cirsim

#endif //CIRSIM_WINDOW_H
