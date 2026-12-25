// live2d_ros node: shows a Live2D model (Cubism Native Samples,
// Cocos2d-x) and switches expression/motion from ROS topics.
//
//   live2d/expression (std_msgs/String): expression id, e.g. "f01"
//   live2d/motion     (std_msgs/String): "group" or "group:no",
//                                        e.g. "Idle" or "TapBody:0"
#include "AppDelegate.h"
#include "RosCommandQueue.hpp"

#include <ros/ros.h>
#include <std_msgs/String.h>

#include <cstdlib>
#include <string>

namespace {

void expressionCallback(const std_msgs::String::ConstPtr& msg)
{
    live2d_ros::Command cmd;
    cmd.type = live2d_ros::Command::Expression;
    cmd.group = msg->data;
    cmd.no = 0;
    live2d_ros::RosCommandQueue::instance().push(cmd);
}

void motionCallback(const std_msgs::String::ConstPtr& msg)
{
    live2d_ros::Command cmd;
    cmd.type = live2d_ros::Command::Motion;
    cmd.no = 0;
    const std::string::size_type pos = msg->data.rfind(':');
    if (pos != std::string::npos) {
        cmd.group = msg->data.substr(0, pos);
        cmd.no = std::atoi(msg->data.substr(pos + 1).c_str());
    } else {
        cmd.group = msg->data;
    }
    live2d_ros::RosCommandQueue::instance().push(cmd);
}

}  // namespace

int main(int argc, char** argv)
{
    ros::init(argc, argv, "live2d_ros");
    ros::NodeHandle nh;
    ros::Subscriber expr_sub =
        nh.subscribe("live2d/expression", 10, expressionCallback);
    ros::Subscriber motion_sub =
        nh.subscribe("live2d/motion", 10, motionCallback);

    // ROS callbacks run on a spinner thread; cocos owns the main thread.
    // Commands are handed over via RosCommandQueue and applied in
    // SampleScene::update().
    ros::AsyncSpinner spinner(1);
    spinner.start();

    AppDelegate app;
    const int rc = cocos2d::Application::getInstance()->run();

    spinner.stop();
    return rc;
}
