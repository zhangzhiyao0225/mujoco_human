cmake_minimum_required(VERSION 3.10)
project(RobotControl)

# ======================
# 基础设置
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_INSTALL_PREFIX ${CMAKE_SOURCE_DIR}/bin CACHE PATH "Install path" FORCE)

# dds 安装路径
set(fastdds_LIB_DIR "${PROJECT_SOURCE_DIR}/lib/dds")

# ======================
# OpenVINO（尽量只用 find_package + openvino::runtime）
# 你之前有两套 OpenVINO 路径，这里先保留 OpenVINO_DIR 这一套
set(OpenVINO_DIR
  "${PROJECT_SOURCE_DIR}/include/l_openvino_toolkit_ubuntu22_2024.0.0.14509.34caeefd078_x86_64/runtime/cmake"
)

# 如果你确实要用项目内 openvino cmake，也可以加 prefix，但不要再全局 link_directories
# list(APPEND CMAKE_PREFIX_PATH "${PROJECT_SOURCE_DIR}/include/openvino/runtime/cmake")

# ======================
# ROS2 / 依赖
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(OpenVINO REQUIRED)
find_package(yaml-cpp REQUIRED)
find_package(fastrtps REQUIRED)
find_package(fastcdr REQUIRED)
find_package(tf2 REQUIRED)

# ======================
# robotcore 源文件（注意：要排除 simulation 目录）
file(GLOB_RECURSE ROBOT_CORE_FILES
  src/log/*.cpp
  src/config/*.cpp
  src/BusMessage/*.cpp
  src/rosControl/*.cpp
  src/robotControl/*.cpp
  src/ovinf/src/*.cc
)

# 把 simulation 目录下的 cpp 从 robotcore 移除（关键修复）
file(GLOB_RECURSE SIMULATION_CPP_FILES
  src/robotControl/simulation/*.cpp
)
list(REMOVE_ITEM ROBOT_CORE_FILES ${SIMULATION_CPP_FILES})

# ======================
# robotcore 共享库
add_library(robotcore SHARED ${ROBOT_CORE_FILES})

# 头文件：挂到 target，避免全局污染
target_include_directories(robotcore
  PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/include/public
    ${PROJECT_SOURCE_DIR}/include/spdlog
    ${PROJECT_SOURCE_DIR}/include/logControl
    ${PROJECT_SOURCE_DIR}/include/thread
    ${PROJECT_SOURCE_DIR}/include/nlohmann
    ${PROJECT_SOURCE_DIR}/include/config
    ${PROJECT_SOURCE_DIR}/include/BusMessage
    ${PROJECT_SOURCE_DIR}/include/rosControl
    ${PROJECT_SOURCE_DIR}/include/robotdds
    /usr/include/eigen3
    ${PROJECT_SOURCE_DIR}/include/openvino/runtime/include
    ${PROJECT_SOURCE_DIR}/include/readerwriterqueue
    ${PROJECT_SOURCE_DIR}/include/ovinf
    ${PROJECT_SOURCE_DIR}/include/robotControl
    ${PROJECT_SOURCE_DIR}/include/pugixml
    ${PROJECT_SOURCE_DIR}/include/bitbot_kernel
    ${PROJECT_SOURCE_DIR}/include/bus
    ${PROJECT_SOURCE_DIR}/include/device
)

ament_target_dependencies(robotcore
  rclcpp
  sensor_msgs
  nav_msgs
  geometry_msgs
  std_msgs
  OpenVINO
  fastcdr
  yaml-cpp
  tf2
)

target_link_libraries(robotcore
  openvino::runtime
  yaml-cpp
  ${fastdds_LIB_DIR}/libsoem.so
  ${fastdds_LIB_DIR}/librobot_ethercat.so
  ${fastdds_LIB_DIR}/libbitbot.so
  fastrtps
  fastcdr
)

set_target_properties(robotcore PROPERTIES
  INSTALL_RPATH "/opt/ros/humble/lib:/usr/local/lib:${PROJECT_SOURCE_DIR}/lib"
)

target_compile_options(robotcore PRIVATE -g -rdynamic)

# ======================
# RobotControl_Dog 可执行
add_executable(RobotControl_Dog src/main.cpp)
target_link_libraries(RobotControl_Dog robotcore)

# ======================
# MuJoCo 仿真桥接节点
list(APPEND CMAKE_PREFIX_PATH "${PROJECT_SOURCE_DIR}/src/mj/install/custom_msgs")
find_package(custom_msgs REQUIRED)

add_executable(mujoco_simulation_bridge
  src/robotControl/simulation/MujocoSimulationBridge.cpp
  src/robotControl/simulation/mujoco_simulation_bridge_main.cpp
)

target_link_libraries(mujoco_simulation_bridge robotcore)

target_include_directories(mujoco_simulation_bridge
  PRIVATE
    ${PROJECT_SOURCE_DIR}/include/robotControl/simulation
    ${PROJECT_SOURCE_DIR}/src/mj/install/custom_msgs/include
)

ament_target_dependencies(mujoco_simulation_bridge
  rclcpp
  sensor_msgs
  geometry_msgs
  std_msgs
  fastcdr
  tf2
  custom_msgs
)

set_target_properties(mujoco_simulation_bridge PROPERTIES
  INSTALL_RPATH
    "/opt/ros/humble/lib:/usr/local/lib:${CMAKE_BINARY_DIR}:${PROJECT_SOURCE_DIR}/lib/websocket:${PROJECT_SOURCE_DIR}/lib/dds:${PROJECT_SOURCE_DIR}/src/mj/install/custom_msgs/lib"
)

target_compile_options(mujoco_simulation_bridge PRIVATE -g -rdynamic)

# ======================
# install
install(TARGETS robotcore DESTINATION lib)
install(TARGETS RobotControl_Dog RUNTIME DESTINATION "${CMAKE_SOURCE_DIR}/bin")
install(TARGETS mujoco_simulation_bridge RUNTIME DESTINATION "${CMAKE_SOURCE_DIR}/bin")