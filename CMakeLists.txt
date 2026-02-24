cmake_minimum_required(VERSION 3.10)
project(RobotControl)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_INSTALL_PREFIX ${CMAKE_SOURCE_DIR}/bin CACHE PATH "Install path" FORCE)

# websocket 安装路径（手动指定）
set(webSocket_INCLUDE_DIR "${PROJECT_SOURCE_DIR}/include/webSocket")
set(webSocket_LIB_DIR "${PROJECT_SOURCE_DIR}/lib/websocket")

# dds 安装路径（手动指定）
set(fastdds_LIB_DIR "${PROJECT_SOURCE_DIR}/lib/dds")

# ovinf 安装路径（手动指定）
set(ovinf_LIB_DIR "${PROJECT_SOURCE_DIR}/lib/ovinf")

# Ros 库
# 添加 custom_msgs 的安装路径到 CMAKE_PREFIX_PATH
list(APPEND CMAKE_PREFIX_PATH "${PROJECT_SOURCE_DIR}/src/mj/src/custom_msgs/install")
list(APPEND CMAKE_PREFIX_PATH "${PROJECT_SOURCE_DIR}/include/l_openvino_toolkit_ubuntu22_2024.0.0.14509.34caeefd078_x86_64/runtime/cmake")


find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(OpenVINO REQUIRED)
find_package(custom_msgs REQUIRED)

# YAML 解析库
find_package(yaml-cpp REQUIRED)

# 尝试查找 ruckig 库
find_path(RUCKIG_INCLUDE_DIR ruckig/ruckig.hpp
    PATHS
    # /usr/include
    # /usr/local/include
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/third_party
)

# 包含头文件目录
include_directories(
    ${PROJECT_SOURCE_DIR}/ovinf-src/include
)

include_directories(
    ${RealSense2_INCLUDE_DIR}
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/include/public
    ${PROJECT_SOURCE_DIR}/include/spdlog
    ${PROJECT_SOURCE_DIR}/include/logControl
    ${PROJECT_SOURCE_DIR}/include/thread
    ${PROJECT_SOURCE_DIR}/include/nlohmann
    ${PROJECT_SOURCE_DIR}/include/config
    ${PROJECT_SOURCE_DIR}/include/BusMessage
    ${PROJECT_SOURCE_DIR}/include/rosControl
    /usr/include/eigen3
    ${PROJECT_SOURCE_DIR}/include/readerwriterqueue
    ${PROJECT_SOURCE_DIR}/include/ovinf
    ${PROJECT_SOURCE_DIR}/include/webSocket
    ${PROJECT_SOURCE_DIR}/include/http
    ${PROJECT_SOURCE_DIR}/include/SocketControl
    ${PROJECT_SOURCE_DIR}/include/robotControl
    ${PROJECT_SOURCE_DIR}/include/pugixml
    ${PROJECT_SOURCE_DIR}/src/mj/install/custom_msgs/include/custom_msgs
)

include_directories(
    /opt/ros/humble/include/actionlib_msgs
    /opt/ros/humble/include/action_msgs
    /opt/ros/humble/include/action_tutorials_interfaces
    /opt/ros/humble/include/ament_index_cpp
    /opt/ros/humble/include/angles
    /opt/ros/humble/include/behaviortree_cpp_v3
    /opt/ros/humble/include/bond
    /opt/ros/humble/include/bondcpp
    /opt/ros/humble/include/builtin_interfaces
    /opt/ros/humble/include/camera_calibration_parsers
    /opt/ros/humble/include/camera_info_manager
    /opt/ros/humble/include/class_loader
    /opt/ros/humble/include/composition_interfaces
    /opt/ros/humble/include/costmap_queue
    /opt/ros/humble/include/cv_bridge
    /opt/ros/humble/include/depthimage_to_laserscan
    /opt/ros/humble/include/diagnostic_msgs
    /opt/ros/humble/include/diagnostic_updater
    /opt/ros/humble/include/dwb_core
    /opt/ros/humble/include/dwb_critics
    /opt/ros/humble/include/dwb_msgs
    /opt/ros/humble/include/dwb_plugins
    /opt/ros/humble/include/example_interfaces
    /opt/ros/humble/include/fastcdr
    /opt/ros/humble/include/fastrtps
    /opt/ros/humble/include/foonathan_memory
    /opt/ros/humble/include/gazebo_msgs
    /opt/ros/humble/include/gazebo_plugins
    /opt/ros/humble/include/gazebo_ros
    /opt/ros/humble/include/geometry_msgs
    /opt/ros/humble/include/image_geometry
    /opt/ros/humble/include/image_tools
    /opt/ros/humble/include/image_transport
    /opt/ros/humble/include/interactive_markers
    /opt/ros/humble/include/intra_process_demo
    /opt/ros/humble/include/joy
    /opt/ros/humble/include/karto_sdk
    /opt/ros/humble/include/kdl_parser
    /opt/ros/humble/include/keyboard_handler
    /opt/ros/humble/include/laser_geometry
    /opt/ros/humble/include/libstatistics_collector
    /opt/ros/humble/include/libyaml_vendor
    /opt/ros/humble/include/lifecycle_msgs
    /opt/ros/humble/include/logging_demo
    /opt/ros/humble/include/map_msgs
    /opt/ros/humble/include/message_filters
    /opt/ros/humble/include/moodycamel
    /opt/ros/humble/include/nav2_amcl
    /opt/ros/humble/include/nav2_behaviors
    /opt/ros/humble/include/nav2_behavior_tree
    /opt/ros/humble/include/nav2_bt_navigator
    /opt/ros/humble/include/nav2_collision_monitor
    /opt/ros/humble/include/nav2_constrained_smoother
    /opt/ros/humble/include/nav2_controller
    /opt/ros/humble/include/nav2_core
    /opt/ros/humble/include/nav2_costmap_2d
    /opt/ros/humble/include/nav_2d_msgs
    /opt/ros/humble/include/nav_2d_utils
    /opt/ros/humble/include/nav2_lifecycle_manager
    /opt/ros/humble/include/nav2_map_server
    /opt/ros/humble/include/nav2_mppi_controller
    /opt/ros/humble/include/nav2_msgs
    /opt/ros/humble/include/nav2_navfn_planner
    /opt/ros/humble/include/nav2_planner
    /opt/ros/humble/include/nav2_regulated_pure_pursuit_controller
    /opt/ros/humble/include/nav2_rotation_shim_controller
    /opt/ros/humble/include/nav2_rviz_plugins
    /opt/ros/humble/include/nav2_smac_planner
    /opt/ros/humble/include/nav2_smoother
    /opt/ros/humble/include/nav2_theta_star_planner
    /opt/ros/humble/include/nav2_util
    /opt/ros/humble/include/nav2_velocity_smoother
    /opt/ros/humble/include/nav2_voxel_grid
    /opt/ros/humble/include/nav2_waypoint_follower
    /opt/ros/humble/include/nav_msgs
    /opt/ros/humble/include/ompl-1.6
    /opt/ros/humble/include/pcl_conversions
    /opt/ros/humble/include/pcl_msgs
    /opt/ros/humble/include/pcl_ros
    /opt/ros/humble/include/pendulum_msgs
    /opt/ros/humble/include/pluginlib
    /opt/ros/humble/include/qt_gui_cpp
    /opt/ros/humble/include/rcl
    /opt/ros/humble/include/rcl_action
    /opt/ros/humble/include/rclcpp
    /opt/ros/humble/include/rclcpp_action
    /opt/ros/humble/include/rclcpp_components
    /opt/ros/humble/include/rclcpp_lifecycle
    /opt/ros/humble/include/rcl_interfaces
    /opt/ros/humble/include/rcl_lifecycle
    /opt/ros/humble/include/rcl_logging_interface
    /opt/ros/humble/include/rcl_yaml_param_parser
    /opt/ros/humble/include/rcpputils
    /opt/ros/humble/include/rcutils
    /opt/ros/humble/include/rmw
    /opt/ros/humble/include/rmw_dds_common
    /opt/ros/humble/include/rmw_fastrtps_cpp
    /opt/ros/humble/include/rmw_fastrtps_shared_cpp
    /opt/ros/humble/include/robot_state_publisher
    /opt/ros/humble/include/rosbag2_compression
    /opt/ros/humble/include/rosbag2_compression_zstd
    /opt/ros/humble/include/rosbag2_cpp
    /opt/ros/humble/include/rosbag2_interfaces
    /opt/ros/humble/include/rosbag2_storage
    /opt/ros/humble/include/rosbag2_storage_default_plugins
    /opt/ros/humble/include/rosbag2_transport
    /opt/ros/humble/include/rosgraph_msgs
    /opt/ros/humble/include/rosidl_runtime_c
    /opt/ros/humble/include/rosidl_runtime_cpp
    /opt/ros/humble/include/rosidl_typesupport_c
    /opt/ros/humble/include/rosidl_typesupport_cpp
    /opt/ros/humble/include/rosidl_typesupport_fastrtps_c
    /opt/ros/humble/include/rosidl_typesupport_fastrtps_cpp
    /opt/ros/humble/include/rosidl_typesupport_interface
    /opt/ros/humble/include/rosidl_typesupport_introspection_c
    /opt/ros/humble/include/rosidl_typesupport_introspection_cpp
    /opt/ros/humble/include/rqt_gui_cpp
    /opt/ros/humble/include/rqt_image_view
    /opt/ros/humble/include/rttest
    /opt/ros/humble/include/rviz_common
    /opt/ros/humble/include/rviz_default_plugins
    /opt/ros/humble/include/rviz_rendering
    /opt/ros/humble/include/sensor_msgs
    /opt/ros/humble/include/shape_msgs
    /opt/ros/humble/include/slam_toolbox
    /opt/ros/humble/include/smclib
    /opt/ros/humble/include/statistics_msgs
    /opt/ros/humble/include/std_msgs
    /opt/ros/humble/include/std_srvs
    /opt/ros/humble/include/stereo_msgs
    /opt/ros/humble/include/teleop_twist_joy
    /opt/ros/humble/include/test_msgs
    /opt/ros/humble/include/tf2
    /opt/ros/humble/include/tf2_bullet
    /opt/ros/humble/include/tf2_eigen
    /opt/ros/humble/include/tf2_eigen_kdl
    /opt/ros/humble/include/tf2_geometry_msgs
    /opt/ros/humble/include/tf2_kdl
    /opt/ros/humble/include/tf2_msgs
    /opt/ros/humble/include/tf2_ros
    /opt/ros/humble/include/tf2_sensor_msgs
    /opt/ros/humble/include/tlsf
    /opt/ros/humble/include/tlsf_cpp
    /opt/ros/humble/include/tracetools
    /opt/ros/humble/include/trajectory_msgs
    /opt/ros/humble/include/turtlebot3_msgs
    /opt/ros/humble/include/turtlesim
    /opt/ros/humble/include/unique_identifier_msgs
    /opt/ros/humble/include/urdf
    /opt/ros/humble/include/urdfdom
    /opt/ros/humble/include/urdfdom_headers
    /opt/ros/humble/include/urdf_parser_plugin
    /opt/ros/humble/include/visualization_msgs
)

link_directories(/opt/ros/humble/lib /usr/local/lib)

# =======================

file(GLOB_RECURSE ROBOT_CORE_FILES 
        ${SERIAL_SOURCES}
        src/log/LogControlManger.cpp
        src/config/RobotConfig.cpp
        src/BusMessage/RobotMessageManger.cpp
        src/BusMessage/RobotMessageNode.cpp
        src/BusMessage/RobotModuleInitializer.cpp
        src/rosControl/robotstatustrans.cpp
        src/rosControl/status_subscriber.cpp
        src/SocketControl/WebControlHander.cpp
        src/SocketControl/WebsocketClient.cpp
        src/SocketControl/WebModule.cpp
        src/rosControl/rosmodule.cpp
        src/rosControl/status_publisher.cpp
        src/robotControl/RobotControlModule.cpp
        src/robotControl/RobotControlHander.cpp
        src/robotControl/data_center/DataCenter.cpp
        src/robotControl/state_machine/RobotState.cpp
        src/robotControl/nodes/joint_default.cpp
        src/robotControl/nodes/joint_down.cpp
        src/robotControl/nodes/joint_passive.cpp
        src/ovinf/src/*.cc
        src/ovinf/src/*.c
    )

add_library(robotcore SHARED
    ${ROBOT_CORE_FILES}
)

target_link_libraries(robotcore
    ruckig
    openvino::runtime
    yaml-cpp
    ${ONNXRUNTIME_LIBRARY}
    ${webSocket_LIB_DIR}/libwebsockets.so
    ${fastdds_LIB_DIR}/libsoem.so
    ${fastdds_LIB_DIR}/librobot_ethercat.so
    ${fastdds_LIB_DIR}/libbitbot.so
    rclcpp
    sensor_msgs__rosidl_typesupport_cpp
    nav_msgs__rosidl_typesupport_cpp
    geometry_msgs__rosidl_typesupport_cpp
    libstatistics_collector
    rcl
    statistics_msgs__rosidl_typesupport_cpp
    tracetools
    rmw
    rcutils
    std_msgs__rosidl_typesupport_cpp
    fastrtps
    fastcdr
    ${PROJECT_SOURCE_DIR}/src/mj/src/custom_msgs/install/custom_msgs/lib/libcustom_msgs__rosidl_typesupport_cpp.so
)

# 设置 robotcore 的 RPATH
set_target_properties(robotcore PROPERTIES
    INSTALL_RPATH "/opt/ros/humble/lib:/usr/local/lib:${PROJECT_SOURCE_DIR}/lib/websocket:${PROJECT_SOURCE_DIR}/lib/dds:${PROJECT_SOURCE_DIR}/src/mj/src/custom_msgs/install/custom_msgs/lib"
    BUILD_WITH_INSTALL_RPATH TRUE
)

add_compile_definitions(
  EIGEN_DONT_VECTORIZE
  EIGEN_DONT_ALIGN_STATICALLY
)

# =======================
add_executable(RobotControl_Dog
    src/main.cpp
)
target_link_libraries(RobotControl_Dog robotcore
    # ${PROJECT_SOURCE_DIR}/src/mj/src/custom_msgs/install/custom_msgs/lib/libcustom_msgs__rosidl_typesupport_cpp.so
)


target_compile_options(RobotControl_Dog PRIVATE -g -rdynamic)

# =======================
# MuJoCo仿真桥接节点
add_executable(mujoco_simulation_bridge 
    src/robotControl/simulation/MujocoSimulationBridge.cpp
    src/robotControl/simulation/mujoco_simulation_bridge_main.cpp
)
# 添加custom_msgs库路径和库文件
target_link_libraries(mujoco_simulation_bridge robotcore
    ${PROJECT_SOURCE_DIR}/src/mj/src/custom_msgs/install/custom_msgs/lib/libcustom_msgs__rosidl_typesupport_cpp.so
)

# 设置 RPATH，确保运行时能找到 custom_msgs 库
set_target_properties(mujoco_simulation_bridge PROPERTIES
    INSTALL_RPATH "/opt/ros/humble/lib:/usr/local/lib:${CMAKE_BINARY_DIR}:${PROJECT_SOURCE_DIR}/lib/websocket:${PROJECT_SOURCE_DIR}/lib/dds:${PROJECT_SOURCE_DIR}/src/mj/src/custom_msgs/install/custom_msgs/lib"
)

target_compile_options(mujoco_simulation_bridge PRIVATE -g -rdynamic)

install(TARGETS robotcore DESTINATION lib)
install(TARGETS RobotControl_Dog RUNTIME DESTINATION "${CMAKE_SOURCE_DIR}/bin")
install(TARGETS mujoco_simulation_bridge RUNTIME DESTINATION "${CMAKE_SOURCE_DIR}/bin")
