//
// Created by wsherman on 5/25/25.
//

#ifndef ANIMATION_REQUESTS_H
#define ANIMATION_REQUESTS_H

#include <string>

namespace cirsim {

class Application;

class AnimationRequests {
public:
    static const int TOTAL_IMAGES;

    explicit AnimationRequests(Application& application_);

    virtual ~AnimationRequests();

    void QueueRequests(const std::string& dirname);

    bool OnIdle();

protected:
    [[nodiscard]] std::string ImageFilePath() const;

    Application& application_;
    const int total_images_;
    std::string dirname_;
    int current_image_index_;
};

} // namespace cirsim

#endif //ANIMATION_REQUESTS_H
