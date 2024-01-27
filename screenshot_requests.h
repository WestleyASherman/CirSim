//
// Created by wsherman on 1/21/24.
//

#ifndef CIRSIM_SCREENSHOT_REQUESTS_H
#define CIRSIM_SCREENSHOT_REQUESTS_H

#include <glibmm/ustring.h>

#include <vector>
#include <deque>
#include <string>

namespace cirsim {

class Application;

class ScreenshotRequest;

class ScreenshotRequests {
public:
    static const int PAGE_UNDEFINED;

    explicit ScreenshotRequests(Application &application_);

    virtual ~ScreenshotRequests();

    [[nodiscard]] int CurrentPageNumber() const;

    void QueueRequests(const std::string &dirname);

    bool OnIdle();

protected:
    [[nodiscard]] std::string ScreenshotBasePath(const std::string &dirname, int page_number,
                                                 const Glib::ustring &page_label) const;

    Application &application_;
    int restore_page_;
    std::deque<ScreenshotRequest> screenshot_requests_;
};

} // namespace cirsim

#endif //CIRSIM_SCREENSHOT_REQUESTS_H
