//
// Created by wsherman on 1/21/24.
//

#include "screenshot_requests.h"

#include <iomanip>
#include <iostream>

#include "window.h"
#include "application.h"
#include "screenshot_request.h"

namespace cirsim {

const int ScreenshotRequests::PAGE_UNDEFINED = -1;

ScreenshotRequests::ScreenshotRequests(Application &application)
        : application_(application),
          restore_page_(PAGE_UNDEFINED),
          screenshot_requests_{} {
}

ScreenshotRequests::~ScreenshotRequests()
= default;

int ScreenshotRequests::CurrentPageNumber() const {
    return screenshot_requests_.empty() ? PAGE_UNDEFINED
                                        : screenshot_requests_.front().page_number_;
}

void ScreenshotRequests::QueueRequests(const std::string &dirname) {
    if (application_.window_ == nullptr) {
        throw std::logic_error("application_.window_ == nullptr");
    }
    Window &window = *application_.window_;

    restore_page_ = window.NotebookGetCurrentPage();
    if (restore_page_ == -1) {
        restore_page_ = PAGE_UNDEFINED;
    }

    screenshot_requests_.clear();
    int n_pages = window.NotebookPageCount();
    for (int page_number = 0; page_number < n_pages; ++page_number) {
        Glib::ustring page_label = window.NotebookPageLabel(page_number);
        std::string base_path = ScreenshotBasePath(dirname, page_number, page_label);
        bool is_text = page_label == "Text";
        screenshot_requests_.emplace_back(page_number, base_path, is_text);
    }
}

bool ScreenshotRequests::OnIdle() {
    if (application_.window_ == nullptr) {
        throw std::logic_error("OnIdle(): application_.window_ == nullptr");
    }
    Window &window = *application_.window_;

    if (screenshot_requests_.empty()) {
        throw std::logic_error("OnIdle(): screenshot_requests_.empty()");
    }
    screenshot_requests_.front().DoSave(window, application_.simulation_);
    screenshot_requests_.pop_front();

    bool invoke_again;
    if (!screenshot_requests_.empty()) {
        invoke_again = true;
        window.NotebookSetPage(screenshot_requests_.front().page_number_);
    } else {
        invoke_again = false;
        if (restore_page_ != PAGE_UNDEFINED) {
            window.NotebookSetPage(restore_page_);
        }
    }
    return invoke_again;
}

std::string ScreenshotRequests::ScreenshotBasePath(const std::string &dirname, int page_number,
                                                   const Glib::ustring &page_label) const {
    std::ostringstream base_path;
    base_path << dirname << "/";
    base_path << std::setfill('0') << std::setw(2) << (page_number + 1);
    base_path << "_" << page_label;
    base_path << "_s" << application_.simulation_.random_seed_;
    return base_path.str();
}

} // namespace cirsim
