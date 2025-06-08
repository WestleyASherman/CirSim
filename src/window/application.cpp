//
// Created by wsherman on 1/20/24.
//

#include "application.h"

#include <giomm.h>
#include <gtkmm/builder.h>

#include "usr_msg_error.h"
#include "configs.h"
#include "window.h"

namespace cirsim {

Application::Application(const std::string& cfg_file_name, int config_id)
    : Gtk::Application(), // ("ws.cirsim", Gio::APPLICATION_NON_UNIQUE)
      simulation_(cfg_file_name, config_id),
      window_(nullptr),
      img_file_chooser_("Save Screenshots", Gtk::FILE_CHOOSER_ACTION_SELECT_FOLDER),
      anim_file_chooser_("Save Animation", Gtk::FILE_CHOOSER_ACTION_SELECT_FOLDER),
      screenshot_requests_(*this),
      animation_requests_(*this) {
    Glib::set_application_name("CirSim");
}

Application::~Application() = default;

Glib::RefPtr<Application> Application::create(const std::string& cfg_file_name, int config_id) {
    return Glib::RefPtr<Application>(new Application(cfg_file_name, config_id));
}

void Application::on_startup() {
    Gtk::Application::on_startup();
    ConnectActions();
    set_menubar(CreateMenubar());
}

void Application::on_activate() {
    CreateWindow();
}

void Application::OnWindowHide() {
    if (window_) {
        delete window_;
        window_ = nullptr;
    }
}

void Application::OnQuitClicked() const {
    if (window_) {
        window_->hide(); // Application exits when last/only child is removed by hide.
    }
}

void Application::OnImgSaveClicked() {
    img_file_chooser_.show();
}

void Application::OnAnimSaveClicked() {
    anim_file_chooser_.show();
}

void Application::OnImgSaveDirChosen(int response_type) {
    img_file_chooser_.hide();
    if (response_type == Gtk::RESPONSE_OK && window_) {
        ScreenshotsSave(img_file_chooser_.get_current_folder());
    }
}

void Application::OnAnimSaveDirChosen(int response_type) {
    anim_file_chooser_.hide();
    if (response_type == Gtk::RESPONSE_OK && window_) {
        AnimationSave(anim_file_chooser_.get_current_folder());
    }
}

void Application::ConnectActions() {
    add_action("img_save", sigc::mem_fun(*this, &Application::OnImgSaveClicked));
    add_action("animation", sigc::mem_fun(*this, &Application::OnAnimSaveClicked));
    add_action("quit", sigc::mem_fun(*this, &Application::OnQuitClicked));
}

void Application::CreateWindow() {

    window_ = new Window(*this);
    window_->get_window();

    ConfigureFileChoosers(*window_);

    add_window(*window_);

    window_->signal_hide().connect(sigc::mem_fun(*this, &Application::OnWindowHide));

    window_->set_show_menubar();
    window_->show();
}

// https://developer-old.gnome.org/gtkmm-tutorial/stable/sec-filechooser.html.en#recentfiles-example
// http://transit.iut2.upmf-grenoble.fr/doc/gtkmm-3.0/tutorial/html/sec-dialogs-filechooserdialog.html
void Application::ConfigureFileChoosers(Window& window) {
    std::vector<Gtk::FileChooserDialog*> file_choosers{&img_file_chooser_, &anim_file_chooser_};
    for (Gtk::FileChooserDialog* file_chooser : file_choosers) {
        file_chooser->set_parent_window(window_->get_window());
        file_chooser->set_transient_for(*window_);
        file_chooser->set_modal(true);
        file_chooser->add_button("_Cancel", Gtk::RESPONSE_CANCEL);
    }

    img_file_chooser_.signal_response()
                     .connect(sigc::mem_fun(*this, &Application::OnImgSaveDirChosen));
    img_file_chooser_.add_button("Save Screenshots", Gtk::RESPONSE_OK);
    img_file_chooser_.set_current_folder("../cirres");

    anim_file_chooser_.signal_response()
                      .connect(sigc::mem_fun(*this, &Application::OnAnimSaveDirChosen));
    anim_file_chooser_.add_button("Save Animation", Gtk::RESPONSE_OK);
    anim_file_chooser_.set_current_folder("../cirres/anim");
}

// https://stackoverflow.com/questions/52265773/gtkmm-take-a-screen-shot-of-an-drawingarea
void Application::ScreenshotsSave(const std::string& dirname) {
    screenshot_requests_.QueueRequests(dirname);
    int current_page = screenshot_requests_.CurrentPageNumber();
    if (current_page != ScreenshotRequests::PAGE_UNDEFINED) {
        window_->NotebookSetPage(current_page);
        auto idle_func = sigc::mem_fun(screenshot_requests_, &ScreenshotRequests::OnIdle);
        Glib::signal_idle().connect(idle_func, Glib::PRIORITY_LOW);
    }
}

// https://stackoverflow.com/questions/52265773/gtkmm-take-a-screen-shot-of-an-drawingarea
void Application::AnimationSave(const std::string& dirname) {
    animation_requests_.QueueRequests(dirname);
    auto idle_func = sigc::mem_fun(animation_requests_, &AnimationRequests::OnIdle);
    Glib::signal_idle().connect(idle_func, Glib::PRIORITY_LOW);
}

// https://developer-old.gnome.org/gtkmm-tutorial/stable/sec-menus-examples.html.en
Glib::RefPtr<Gio::Menu> Application::CreateMenubar() {

    Glib::RefPtr<Gtk::Builder> builder = Gtk::Builder::create();

    try {
        builder->add_from_string(CreateMenuBarXml());
    } catch (const Glib::Error& e) {
        throw UsrMsgError("Building menus failed: " + e.what());
    }

    Glib::RefPtr<Glib::Object> menubar_object = builder->get_object("menubar");
    Glib::RefPtr<Gio::Menu> menubar = Glib::RefPtr<Gio::Menu>::cast_dynamic(menubar_object);
    if (!menubar) {
        throw std::logic_error("menubar object not found");
    }

    return menubar;
}

Glib::ustring Application::CreateMenuBarXml() {
    return "<interface>"
        "  <menu id='menubar'>"
        "    <submenu>"
        "      <attribute name='label' translatable='yes'>_File</attribute>"
        "      <section>"
        "        <item>"
        "          <attribute name='label' translatable='yes'>Save _Tabs</attribute>"
        "          <attribute name='action'>app.img_save</attribute>"
        //"          <attribute name='accel'>&lt;Primary&gt;t</attribute>"
        "        </item>"
        "      </section>"
        "      <section>"
        "        <item>"
        "          <attribute name='label' translatable='yes'>_Save Sim</attribute>"
        "          <attribute name='action'>app.sim_save</attribute>"
        "        </item>"
        "        <item>"
        "          <attribute name='label' translatable='yes'>_Load Sim</attribute>"
        "          <attribute name='action'>app.sim_load</attribute>"
        "        </item>"
        "      </section>"
        "      <section>"
        "        <item>"
        "          <attribute name='label' translatable='yes'>_Animation</attribute>"
        "          <attribute name='action'>app.animation</attribute>"
        "        </item>"
        "      </section>"
        "      <section>"
        "        <item>"
        "          <attribute name='label' translatable='yes'>_Quit</attribute>"
        "          <attribute name='action'>app.quit</attribute>"
        "          <attribute name='accel'>&lt;Primary&gt;q</attribute>"
        "        </item>"
        "      </section>"
        "    </submenu>"
        "  </menu>"
        "</interface>";
}

} // namespace cirsim
