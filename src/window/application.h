//
// Created by wsherman on 1/20/24.
//

#ifndef CIRSIM_APPLICATION_H
#define CIRSIM_APPLICATION_H

#include <gtkmm/application.h>
#include <gtkmm/filechooserdialog.h>

#include "animation_requests.h"
#include "simulation.h"
#include "screenshot_request.h"
#include "screenshot_requests.h"

namespace cirsim {

class Window;

class Application : public Gtk::Application {
public:
    explicit Application(const std::string& cfg_file_name, int config_id);

    ~Application() override;

    static Glib::RefPtr<Application> create(const std::string& cfg_file_name, int config_id);

    void on_startup() override;

    void on_activate() override;

    void OnWindowHide();

    void OnQuitClicked() const;

    void OnImgSaveClicked();

    void OnAnimSaveClicked();

    void OnImgSaveDirChosen(int response_type);

    void OnAnimSaveDirChosen(int response_type);

    //void OnSimSaveClicked() const;

    //void OnSimLoadClicked();

    //void OnSimLoadFileChosen(int response_type);

    Simulation simulation_;
    Window* window_;

protected:
    void ConnectActions();

    void CreateWindow();

    void ConfigureFileChoosers(Window& window);

    void ScreenshotsSave(const std::string& dirname);

    void AnimationSave(const std::string& dirname);

    static Glib::RefPtr<Gio::Menu> CreateMenubar();

    static Glib::ustring CreateMenuBarXml();

    Gtk::FileChooserDialog img_file_chooser_;
    Gtk::FileChooserDialog anim_file_chooser_;
    ScreenshotRequests screenshot_requests_;
    AnimationRequests animation_requests_;
};

} // namespace cirsim

#endif //CIRSIM_APPLICATION_H
