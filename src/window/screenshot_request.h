//
// Created by wsherman on 1/20/24.
//

#ifndef CIRSIM_SCREENSHOT_REQUEST_H
#define CIRSIM_SCREENSHOT_REQUEST_H

#include <string>

namespace cirsim {

class Window;

class Simulation;

class ScreenshotRequest {
public:
    explicit ScreenshotRequest(int page_number, std::string base_path, bool is_text);

    virtual ~ScreenshotRequest();

    void DoSave(Window& window, const Simulation& simulation);

    const int page_number_;

protected:
    void SavePng(Window& window);

    void SaveTxt(const Simulation& simulation) const;

    const std::string base_path_;
    const bool is_text_;
};

} // namespace cirsim

#endif //CIRSIM_SCREENSHOT_REQUEST_H
