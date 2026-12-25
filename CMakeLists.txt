cmake_minimum_required(VERSION 3.10)
project(live2d_ros)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra -Wno-reorder -fPIC)

# --- Cubism SDK location -------------------------------------------------
# Point CUBISM_SDK_ROOT at an unpacked CubismNativeSamples-4-r.1 tree,
# either with -DCUBISM_SDK_ROOT=/path or the CUBISM_SDK_ROOT env var.
if(NOT DEFINED CUBISM_SDK_ROOT AND DEFINED ENV{CUBISM_SDK_ROOT})
  set(CUBISM_SDK_ROOT "$ENV{CUBISM_SDK_ROOT}")
endif()
set(CUBISM_SDK_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../../CubismNativeSamples-4-r.1"
    CACHE PATH "Path to CubismNativeSamples-4-r.1")
set(SDK_ROOT_PATH "${CUBISM_SDK_ROOT}")
set(CORE_PATH "${SDK_ROOT_PATH}/Core")
set(FRAMEWORK_PATH "${SDK_ROOT_PATH}/Framework")
set(COCOS2DX_ROOT_PATH "${SDK_ROOT_PATH}/Samples/Cocos2d-x/thirdParty/cocos2d")
set(RES_PATH "${SDK_ROOT_PATH}/Samples/Resources")

if(NOT EXISTS "${FRAMEWORK_PATH}/CMakeLists.txt" OR
   NOT EXISTS "${CORE_PATH}/include" OR
   NOT EXISTS "${COCOS2DX_ROOT_PATH}/cocos/CMakeLists.txt")
  message(FATAL_ERROR
    "Cubism SDK not found under CUBISM_SDK_ROOT=${CUBISM_SDK_ROOT}\n"
    "Download Cubism SDK for Native (CubismNativeSamples-4-r.1) from Live2D, "
    "unpack it, and configure with -DCUBISM_SDK_ROOT=/path/to/CubismNativeSamples-4-r.1 "
    "or set the CUBISM_SDK_ROOT environment variable.")
endif()

find_package(catkin REQUIRED COMPONENTS roscpp std_msgs)

catkin_package(
  INCLUDE_DIRS include
  LIBRARIES live2d_ros
  CATKIN_DEPENDS roscpp std_msgs
)

include_directories(include ${catkin_INCLUDE_DIRS})

# --- Cubism Framework ----------------------------------------------------
set(FRAMEWORK_SOURCE OpenGL)
add_subdirectory(${FRAMEWORK_PATH} ${CMAKE_CURRENT_BINARY_DIR}/Framework)
target_compile_definitions(Framework PUBLIC CSM_TARGET_COCOS CSM_TARGET_LINUX_GL)

# --- Cubism Core (prebuilt static lib) -----------------------------------
add_library(Live2DCubismCore STATIC IMPORTED)
set_target_properties(Live2DCubismCore PROPERTIES
  IMPORTED_LOCATION ${CORE_PATH}/lib/linux/x86_64/libLive2DCubismCore.a
  INTERFACE_INCLUDE_DIRECTORIES ${CORE_PATH}/include)

# --- cocos2d + sample app library ----------------------------------------
add_subdirectory(src/lib)

add_executable(live2d_ros_node src/test_1.cpp)
target_link_libraries(live2d_ros_node
  live2d_ros Framework Live2DCubismCore cocos2d ${catkin_LIBRARIES})
