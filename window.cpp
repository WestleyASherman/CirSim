//
// Created by wsherman on 1/20/24.
//

#include "window.h"

#include <gtkmm/builder.h>
#include <iomanip>
#include <giomm.h>
#include <iostream>

#include "usr_msg_error.h"
#include "configs.h"
#include "application.h"
//#include "trace_plot_factory.h"
//#include "hist_plot_factory.h"
//#include "seq_plot_factory.h"

namespace cirsim {

Window::Window(Application &application)
        : Gtk::ApplicationWindow(),
          application_(application),
          all_box_(Gtk::ORIENTATION_VERTICAL),
          main_notebook_(),
          scrolled_window_(),
          text_view_(),
          control_box_(Gtk::ORIENTATION_HORIZONTAL),
          step_button_("Step"),
          steps_combobox_(),
          start_button_("Start"),
          stop_button_("Stop"),
          quit_button_("Quit"),
        //save_button_("Save"),
        //load_button_("Load"),
          iteration_label_("I 0"),
          energy_label_("E -"),
          idle_connections_(),
          all_pos_drawing_(*this),
        //trace_plots_(),
        //hist_plots_(),
          iterations_per_display_(/*100*/500000/*1000000*/),
          remaining_steps_(0) {
    set_default_size(800, 850);

    step_button_.signal_clicked().connect(sigc::mem_fun(*this, &Window::OnStepClicked));

    // https://developer-old.gnome.org/gtkmm-tutorial/stable/combobox-example-simple.html.en
    steps_combobox_.append("1");
    steps_combobox_.append("10");
    steps_combobox_.append("100");
    steps_combobox_.append("1000");
    steps_combobox_.set_active(0);

    start_button_.signal_clicked().connect(sigc::mem_fun(*this, &Window::OnStartClicked));
    stop_button_.signal_clicked().connect(sigc::mem_fun(*this, &Window::OnStopClicked));
    quit_button_.signal_clicked().connect(sigc::mem_fun(application_, &Application::OnQuitClicked));

    text_view_.get_buffer()->set_text(application_.simulation_.GetDescription());
    text_view_.set_monospace(true);

    scrolled_window_.add(text_view_);
    scrolled_window_.set_policy(Gtk::POLICY_AUTOMATIC, Gtk::POLICY_AUTOMATIC);

    //TracePlotFactory tracePlotFactory(application_.simulation_);
    //for (const std::shared_ptr<TracePlot> &trace: tracePlotFactory.CreateAtomKinPlots()) {
    //    trace_plots_.push_back(trace);
    //}

    //SeqPlotFactory seqPlotFactory(application_.simulation_);
    //for (const std::shared_ptr<SeqPlot> &seq_plot: seqPlotFactory.CreateFlowCellPlots()) {
    //    seq_plots_.push_back(seq_plot);
    //}

    //HistPlotFactory histPlotFactory(application_.simulation_);
    //for (const std::shared_ptr<HistPlot> &hist: histPlotFactory.CreateAtomKinPlots()) {
    //    hist_plots_.push_back(hist);
    //}

    main_notebook_.set_scrollable(true);
    main_notebook_.append_page(all_pos_drawing_, "Positions");
    main_notebook_.append_page(scrolled_window_, "Text");
    //for (const std::shared_ptr<TracePlot> &trace_plot: trace_plots_) {
    //    main_notebook_.append_page(*trace_plot, trace_plot->label_);
    //}
    //for (const std::shared_ptr<SeqPlot> &seq_plot: seq_plots_) {
    //    main_notebook_.append_page(*seq_plot, seq_plot->label_);
    //}
    //for (const std::shared_ptr<HistPlot> &hists: hist_plots_) {
    //    main_notebook_.append_page(*hists, hists->label_);
    //}

    control_box_.pack_start(step_button_, Gtk::PACK_EXPAND_PADDING);
    control_box_.pack_start(steps_combobox_, Gtk::PACK_EXPAND_PADDING);
    control_box_.pack_start(start_button_, Gtk::PACK_EXPAND_PADDING);
    control_box_.pack_start(stop_button_, Gtk::PACK_EXPAND_PADDING);
    control_box_.pack_start(quit_button_, Gtk::PACK_EXPAND_PADDING);
    control_box_.pack_start(iteration_label_, Gtk::PACK_EXPAND_PADDING);
    control_box_.pack_start(energy_label_, Gtk::PACK_EXPAND_PADDING);

    all_box_.pack_start(main_notebook_, Gtk::PACK_EXPAND_WIDGET);
    all_box_.pack_start(control_box_, Gtk::PACK_SHRINK);

    add(all_box_);
    show_all_children();
}

Window::~Window() = default;

void Window::DrawSimulation() {
    std::stringstream ss;
    ss << "I " << application_.simulation_.iteration_;
    iteration_label_.set_text(ss.str());

    ss.str(std::string());
    ss << "E " << std::setprecision(8) << application_.simulation_.total_energy();
    energy_label_.set_text(ss.str());

    main_notebook_.queue_draw();

    UpdateTextView();
}

int Window::NotebookPageCount() {
    return main_notebook_.get_n_pages();
}

int Window::NotebookGetCurrentPage() {
    return main_notebook_.get_current_page();
}

void Window::NotebookSetPage(int page_number) {
    main_notebook_.set_current_page(page_number);
    main_notebook_.queue_draw();
    //DrawSimulation();
}

// https://stackoverflow.com/questions/2297185/get-label-from-notebook-tab
Glib::ustring Window::NotebookPageLabel(int page_number) {
    return main_notebook_.get_tab_label_text(*(main_notebook_.get_nth_page(page_number)));
}

void Window::add(Widget &widget) {
    Gtk::Window::add(widget);
}

void Window::OnSimulationChanged() {
    // nothing to do for now
}

void Window::UpdateTextView() {
    std::string text = application_.simulation_.Text();
    text_view_.get_buffer()->set_text(text);
    text_view_.queue_draw();
}

bool Window::OnIdleSingleStep() {
    application_.simulation_.DoTimeStep();
    OnSimulationChanged();
    --remaining_steps_;
    if (remaining_steps_ == 0 ||
        application_.simulation_.iteration_ % iterations_per_display_ == 0) {
        DrawSimulation();
    }
    return remaining_steps_ > 0;
}

bool Window::OnIdleKeepStepping() {
    application_.simulation_.DoTimeStep();
    OnSimulationChanged();
    if (application_.simulation_.iteration_ % iterations_per_display_ == 0) {
        DrawSimulation();
    }
    return true;
}

void Window::ClearIdleSteps() {
    while (!idle_connections_.empty()) {
        idle_connections_.top().disconnect();
        idle_connections_.pop();
    }
}

void Window::OnStepClicked() {
    ClearIdleSteps();
    Glib::ustring steps_text = steps_combobox_.get_active_text();
    remaining_steps_ = std::stoul(steps_text, nullptr, 0);
    auto mf = sigc::mem_fun(*this, &Window::OnIdleSingleStep);
    idle_connections_.push(Glib::signal_idle().connect(mf));
}

void Window::OnStartClicked() {
    ClearIdleSteps();
    auto mf = sigc::mem_fun(*this, &Window::OnIdleKeepStepping);
    idle_connections_.push(Glib::signal_idle().connect(mf));
}

void Window::OnStopClicked() {
    ClearIdleSteps();
    DrawSimulation();
}

} // namespace cirsim
