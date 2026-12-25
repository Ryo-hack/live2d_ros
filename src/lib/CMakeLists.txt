# cocos2d engine (from the Cubism SDK sample tree)
if(NOT TARGET cocos2d)
  set(CMAKE_MODULE_PATH ${COCOS2DX_ROOT_PATH}/cmake/Modules)
  include(CocosBuildSet)
  add_subdirectory(${COCOS2DX_ROOT_PATH}/cocos
                   ${CMAKE_CURRENT_BINARY_DIR}/cocos/core)
endif()

add_library(live2d_ros
  AppDelegate.cpp
  LAppAllocator.cpp
  LAppDefine.cpp
  LAppLive2DManager.cpp
  LAppModel.cpp
  LAppPal.cpp
  LAppSprite.cpp
  LAppView.cpp
  SampleScene.cpp
  TouchManager.cpp
)
target_include_directories(live2d_ros PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/../../include ${catkin_INCLUDE_DIRS})
target_link_libraries(live2d_ros
  cocos2d Framework Live2DCubismCore ${catkin_LIBRARIES})
