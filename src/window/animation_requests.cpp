//
// Created by wsherman on 5/25/25.
//
#include "animation_requests.h"

#include <iomanip>
#include <iostream>

#include "window.h"
#include "application.h"

namespace cirsim {

AnimationRequests::AnimationRequests(Application& application)
    : application_(application),
      total_images_(80), //(2000),
      current_image_index_(total_images_) {
}

AnimationRequests::~AnimationRequests()
= default;

void AnimationRequests::QueueRequests(const std::string& dirname) {
    dirname_ = dirname;
    current_image_index_ = 0;
}

bool AnimationRequests::OnIdle() {
    if (application_.window_ == nullptr) {
        throw std::logic_error("OnIdle(): application_.window_ == nullptr");
    }
    Window& window = *application_.window_;

    Glib::RefPtr<Gdk::Window> win = window.get_window();
    int width = win->get_width();
    int height = win->get_height();
    Glib::RefPtr<Gdk::Pixbuf> pixels = Gdk::Pixbuf::create(win, 0, 0, width, height);

    std::string img_file_path = ImageFilePath();
    pixels->save(img_file_path, "png");

    std::cout << "Saved: " << img_file_path << std::endl;

    window.DoAnimationStep();

    current_image_index_++;
    return current_image_index_ < total_images_;
}

std::string AnimationRequests::ImageFilePath() const {
    std::ostringstream img_path;
    img_path << dirname_ << "/img";
    img_path << std::setfill('0') << std::setw(2) << current_image_index_;
    img_path << ".png";
    return img_path.str();
}

} // namespace cirsim
