# live2d_ros

ROS Melodic node that displays a Live2D Cubism model (Cubism Native
Samples 4-r.1, Cocos2d-x sample) and switches expression/motion from
ROS topics.

## Requirements

- ROS Melodic (Ubuntu 18.04). Docker image `ros:melodic` is the
  easiest way to get this environment today.
- Live2D Cubism SDK for Native, `CubismNativeSamples-4-r.1`,
  downloaded from Live2D (license agreement required; the SDK and
  model files are **not** included in this repository).
- A Live2D model in the SDK sample resources
  (`Samples/Resources`, e.g. the bundled Haru sample), selected via
  `LAppDefine` (`ModelDir` / `ModelDirSize`).

Original setup notes: https://qiita.com/Ryo-hack/items/6cfc3694f7edc5adf05a

## Build

```sh
mkdir -p ~/catkin_ws/src && cd ~/catkin_ws/src
git clone <this repo> live2d_ros
cd ~/catkin_ws
export CUBISM_SDK_ROOT=/path/to/CubismNativeSamples-4-r.1
catkin_make
# or: catkin_make -DCUBISM_SDK_ROOT=/path/to/CubismNativeSamples-4-r.1
```

If the SDK is missing, CMake stops with a message explaining how to
set `CUBISM_SDK_ROOT`.

## Run

```sh
source ~/catkin_ws/devel/setup.bash
roscore &
rosrun live2d_ros live2d_ros_node
```

Switch expression / motion from another terminal:

```sh
rostopic pub -1 /live2d/expression std_msgs/String "data: 'f01'"
rostopic pub -1 /live2d/motion std_msgs/String "data: 'TapBody:0'"
rostopic pub -1 /live2d/motion std_msgs/String "data: 'Idle'"
```

Motion format is `group` or `group:no`. Valid expression ids and
motion groups depend on the loaded model.

## Status / limitations

- Melodic / C++11 only; not ported to ROS 2.
- Full build verification requires the Cubism SDK and a Melodic
  environment (GUI/OpenGL for display).
- Single model (index 0) is controlled by the topics.
- Sample application code is governed by the Live2D Open Software
  License; Cubism Core/Framework and models keep their own licenses.
