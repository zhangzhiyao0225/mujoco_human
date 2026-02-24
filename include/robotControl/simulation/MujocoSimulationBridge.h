#pragma once

#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joint_state.hpp"
#include "sensor_msgs/msg/imu.hpp"
#include "robotdds/RobotData.h"
#include "robotdds/RobotRecvData.h"
#include "bitbot_kernel/kernel/kernel_dds_pub_base.h"
#include "bitbot_kernel/kernel/kernel_dds_pub_tpl.hpp"
#include "bitbot_kernel/kernel/kernel_dds_sub_base.h"
#include "bitbot_kernel/kernel/kernel_dds_sub_tpl.hpp"
#include <thread>
#include <mutex>
#include <map>
#include <string>
#include <memory>
#include <vector>
#include <chrono>
#include <cstdint>

// 包含完整的ROS2消息类型定义（需要在实现文件中确保路径正确）
// 注意：需要先编译安装custom_msgs包
#include "custom_msgs/msg/actuator_cmds.hpp"

/**
 * @brief MuJoCo仿真桥接节点
 * 
 * 独立的节点，负责在MuJoCo仿真（ROS2）和控制框架（DDS）之间进行数据转换：
 * - 订阅ROS2的joint_states和imu_data，转换为RobotData并通过DDS发布
 * - 订阅DDS的RobotControlCommand，转换为ROS2的ActuatorCmds并发布
 * 
 * 这个节点和硬件接口节点是二选一的关系，控制节点通过DDS与它们通信
 */
class MujocoSimulationBridge
{
public:
    MujocoSimulationBridge();
    ~MujocoSimulationBridge();

    /**
     * @brief 初始化仿真桥接节点
     * @param joint_name_mapping 关节名称映射：mujoco关节名 -> 电机索引（0-13）
     * @param actuator_name_mapping 执行器名称映射：电机索引 -> mujoco执行器名
     * @param model_id_sequence MuJoCo顺序下每个关节对应的ModelId（与控制节点一致）
     */
    void initialize(const std::map<std::string, size_t>& joint_name_mapping,
                    const std::map<size_t, std::string>& actuator_name_mapping,
                    const std::vector<uint32_t>& model_id_sequence);

    /**
     * @brief 启动节点（启动ROS2和DDS）
     */
    void start();

    /**
     * @brief 停止节点
     */
    void stop();

    /**
     * @brief 运行节点（阻塞调用）
     */
    void run();

private:
    /**
     * @brief ROS2回调：处理joint_states消息
     */
    void jointStateCallback(const sensor_msgs::msg::JointState::SharedPtr msg);

    /**
     * @brief ROS2回调：处理imu_data消息
     */
    void imuCallback(const sensor_msgs::msg::Imu::SharedPtr msg);

public:
    /**
     * @brief DDS回调：处理RobotControlCommand（公开方法，供DDS处理器调用）
     */
    void onRobotControlCommand(RobotControlCommand&& cmd);

private:

    /**
     * @brief 将joint_states和imu_data转换为RobotData并发布
     */
    void publishRobotData();

    /**
     * @brief 将RobotControlCommand转换为ROS2 ActuatorCmds并发布
     */
    void publishActuatorCommands(const RobotControlCommand& cmd);

    /**
     * @brief ROS2节点spin线程函数
     */
    void rosSpinThread();

    /**
     * @brief DDS订阅处理线程函数
     */
    void ddsSubscriberThread();

    /**
     * @brief 获取指定索引的ModelId（若未配置则回退为索引值）
     */
    uint32_t getModelIdForIndex(size_t motor_idx) const;

private:
    // ROS2节点
    std::shared_ptr<rclcpp::Node> ros_node_;
    std::thread ros_spin_thread_;
    bool ros_running_;

    // ROS2订阅者
    rclcpp::Subscription<sensor_msgs::msg::JointState>::SharedPtr joint_state_sub_;
    rclcpp::Subscription<sensor_msgs::msg::Imu>::SharedPtr imu_sub_;

    // ROS2发布者
    rclcpp::Publisher<custom_msgs::msg::ActuatorCmds>::SharedPtr actuator_cmd_pub_;

    // DDS发布者（发布RobotData）
    std::shared_ptr<bitbot::BackPublisher> robot_data_publisher_;

    // DDS订阅者（订阅RobotControlCommand）
    std::shared_ptr<bitbot::BackSubscriber> robot_control_command_subscriber_;

    // 关节名称映射：mujoco关节名 -> 电机索引（0-13）
    std::map<std::string, size_t> joint_name_to_motor_idx_;

    // 执行器名称映射：电机索引 -> mujoco执行器名
    std::map<size_t, std::string> motor_idx_to_actuator_name_;

    // MuJoCo顺序下的ModelId列表（底层索引 -> ModelId）
    std::vector<uint32_t> motor_model_ids_;
    
    // ModelId到底层索引的反向映射（ModelId -> 底层索引）
    std::map<uint32_t, size_t> model_id_to_motor_idx_;
    
    // 底层索引到控制层索引的映射（底层索引 -> 控制层索引）
    std::map<size_t, size_t> bottom_to_control_idx_map_;

    // 最新的关节状态和IMU数据（用于组合成RobotData）
    sensor_msgs::msg::JointState latest_joint_state_;
    sensor_msgs::msg::Imu latest_imu_;
    std::mutex data_mutex_;
    bool has_joint_state_;
    bool has_imu_;

    // 互斥锁
    std::mutex mutex_;

    // 是否已初始化
    bool initialized_;

    // DDS订阅处理
    std::thread dds_subscriber_thread_;
    bool dds_running_;

    size_t MOTOR_Count = 24;  // 电机数量
};

