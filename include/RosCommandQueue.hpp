#pragma once
// Thread-safe queue for ROS -> render-thread commands.
// ROS callbacks (AsyncSpinner thread) push; SampleScene::update (cocos
// main thread) drains and applies to the model.
#include <mutex>
#include <queue>
#include <string>

namespace live2d_ros {

struct Command {
    enum Type { Expression, Motion } type;
    std::string group;  // expression id, or motion group
    int no;             // motion index (Motion only)
};

class RosCommandQueue {
public:
    static RosCommandQueue& instance() {
        static RosCommandQueue q;
        return q;
    }
    void push(const Command& cmd) {
        std::lock_guard<std::mutex> lock(mutex_);
        queue_.push(cmd);
    }
    bool pop(Command& cmd) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (queue_.empty()) return false;
        cmd = queue_.front();
        queue_.pop();
        return true;
    }
private:
    std::mutex mutex_;
    std::queue<Command> queue_;
};

}  // namespace live2d_ros
