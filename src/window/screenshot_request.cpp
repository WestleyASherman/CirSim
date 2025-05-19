//
// Created by wsherman on 1/20/24.
//

#include "screenshot_request.h"

#include <glibmm/refptr.h>
#include <gdkmm/window.h>
#include <gdkmm/pixbuf.h>

#include <iostream>
#include <fstream>
#include <utility>
#include <thread>

#include "window.h"

namespace cirsim {

ScreenshotRequest::ScreenshotRequest(int page_number, std::string base_path, bool is_text)
        : page_number_(page_number),
          base_path_(std::move(base_path)),
          is_text_(is_text) {
}

ScreenshotRequest::~ScreenshotRequest()
= default;

void ScreenshotRequest::DoSave(Window &window, const Simulation &simulation) {
    SavePng(window);
    if (is_text_) {
        SaveTxt(simulation);
    }
}

void ScreenshotRequest::SavePng(Window &window) {
    //std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::string png_file = base_path_ + ".png";
    //std::string jpg_file = base_path_ + ".jpg";
    Glib::RefPtr<Gdk::Window> win = window.get_window();
    int width = win->get_width();
    int height = win->get_height();
    //window.queue_draw();
    //Cairo::RefPtr<Cairo::Surface> surface = win->get_offscreen_surface();
    //Cairo::RefPtr<Cairo::Surface> surface = win->create_similar_image_surface();
    //surface->write_to_png(png_file);
    //win->freeze_updates();
    //int width = window.get_width();
    //int height = window.get_height();
    Glib::RefPtr<Gdk::Pixbuf> pixels = Gdk::Pixbuf::create(win, 0, 0, width, height);
    //Glib::RefPtr<Gdk::Pixbuf> pixels_copy = pixels->copy();
    pixels->save(png_file, "png");
    //win->thaw_updates();
    std::cout << "Saved: " << png_file << std::endl;
    //pixels->save(jpg_file, "jpeg");
    //std::cout << "Saved: " << jpg_file << std::endl;
}

void ScreenshotRequest::SaveTxt(const Simulation &simulation) const {
    std::string txt_file = base_path_ + ".txt";
    std::ofstream out(txt_file);
    out << simulation.Text();
    out.close();
    std::cout << "Saved: " << txt_file << std::endl;
}

} // namespace cirsim
