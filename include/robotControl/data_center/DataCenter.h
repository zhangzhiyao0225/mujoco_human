
#ifndef DATACENTER_H
#define DATACENTER_H

#pragma once

#include "utils/csv_logger.hpp"
#include "robotControl/data_center/ThreadSafeData.h"
#include "robotdds/RobotData.h"
#include "robotdds/RobotRecvData.h"
#include "BusMessage/RobotCommandID.h"
#include <array>
#include <cstdint>
#include <cstddef>
#include <map>
#include <vector>
#include <iostream>
#include <unordered_map>
#include "Sigleton.h"
#include "PublicDefine.h"
#include "geometry_msgs/msg/twist.hpp"
#include <variant>
#include <type_traits>

/**
 * @brief 最大关节数量（由DDS协议定义，数组大小固定）
 */
constexpr size_t MAX_JOINT_NUM = 24;

/**
 * @brief 默认关节数量（实际使用的关节数量，可在配置中修改）
 */
constexpr size_t DEFAULT_JOINT_NUM = 24;

/**
 * @brief 默认阻尼系数
 */
constexpr double DEFAULT_KD = 0.5;

/**
 * @brief 机器人控制状态机状态枚举
 */
enum class ControlStateMachineID : int32_t
{
    INVALID = -1, // 无效状态
    PASSIVE = 0,  // 被动模式
    DEFAULT = 1,  // 默认模式
    DOWN = 2,     // 下蹲模式
    TEST = 3,     // 测试模式
    RL_Stant_CONTROL = 4, // 强化学习控制模式
    RL_Walk_CONTROL = 5,  // 强化学习控制模式
    RL_Robust_CONTROL = 6,   // 强化学习控制模式
};

/**
 * @brief 速度指令结构体
 */
struct VelocityCommand
{
    double linear_x = 0.0;  // x方向线速度
    double linear_y = 0.0;  // y方向线速度
    double angular_z = 0.0; // z方向角速度
};
struct JointInfo
{
    std::string name;   // "l_hip_p"
    int model_id;       // 0~23
    int sign;           // +1 / -1
    int kp;
    float kd;
    int index;          // 在 joint_names_ 里的顺序
    double angle;        // 初始角度
    int enable;           
};


/**
 * @brief 数据中心类
 *
 * 统一管理机器人控制相关的所有数据，提供线程安全的读写接口
 * 存储的数据包括：
 * - 关节状态（14个电机状态）
 * - IMU信息
 * - 用户指令
 * - 关节命令（14个电机命令）
 * - 状态机编号
 */
class DataCenter
{
public:
    DataCenter();

    // ========== 状态机编号相关接口 ==========

    /**
     * @brief 更新状态机编号
     * @param state_id 状态机状态ID
     */
    void updateStateMachineID(ControlStateMachineID state_id);

    // ========== 关节数量相关接口 ==========

    /**
     * @brief 更新关节数量
     * @param joint_num 关节数量
     */
    void updateJointNum(size_t joint_num);

    /**
     * @brief 读取关节数量
     * @return 关节数量
     */
    size_t getJointNum() const;

    // ========== 直接访问接口（用于手动加锁解锁）==========

    /**
     * @brief 获取关节状态的 ThreadSafeData 引用（用于手动加锁解锁）
     * @return ThreadSafeData 引用
     *
     * 使用示例：
     *   auto& motor_states = DataCenterInstance->getMotorStatesData();
     *   motor_states.LockWrite();
     *   motor_states.GetPtr()->at(0).CurrentPosition(1.0);
     *   motor_states.UnlockWrite();
     */
    ThreadSafeData<std::array<MotorState, MAX_JOINT_NUM>> &getMotorStatesData() { return motor_states_; }
    const ThreadSafeData<std::array<MotorState, MAX_JOINT_NUM>> &getMotorStatesData() const { return motor_states_; }

    /**
     * @brief 获取IMU数据的 ThreadSafeData 引用
     */
    ThreadSafeData<IMUData> &getIMUDataData() { return imu_data_; }
    const ThreadSafeData<IMUData> &getIMUDataData() const { return imu_data_; }

    /**
     * @brief 获取用户指令的 ThreadSafeData 引用
     */
    ThreadSafeData<RobotMessageID> &getUserCommandData() { return user_command_; }
    const ThreadSafeData<RobotMessageID> &getUserCommandData() const { return user_command_; }

    /**
     * @brief 获取关节命令的 ThreadSafeData 引用
     */
    ThreadSafeData<std::array<MotorCommand, MAX_JOINT_NUM>> &getMotorCommandsData() { return motor_commands_; }
    const ThreadSafeData<std::array<MotorCommand, MAX_JOINT_NUM>> &getMotorCommandsData() const { return motor_commands_; }

    /**
     * @brief 获取状态机编号的 ThreadSafeData 引用
     */
    ThreadSafeData<ControlStateMachineID> &getStateMachineIDData() { return state_machine_id_; }
    const ThreadSafeData<ControlStateMachineID> &getStateMachineIDData() const { return state_machine_id_; }

    /**
     * @brief 获取速度指令的 ThreadSafeData 引用
     */
    ThreadSafeData<VelocityCommand> &getVelocityCommandData() { return velocity_command_; }
    const ThreadSafeData<VelocityCommand> &getVelocityCommandData() const { return velocity_command_; }

    /**
     * @brief 更新速度指令
     * @param linear_x x方向线速度
     * @param linear_y y方向线速度（可选，默认为0）
     * @param angular_z z方向角速度
     */
    void updateVelocityCommand(double linear_x, double angular_z, double linear_y = 0.0);

    // ========== 电机方向相关接口 ==========
//    /**
//       * @brief 更新电机方向信息
//       * @param motor_id 电机ID
//       * @param direction 电机方向（+1 或 -1）
//       */
//      void updateMotorSign(int motor_id, int direction);

//      /**
//       * @brief 根据电机ID获取电机方向
//       * @param motor_id 电机ID
//       * @param direction 输出参数，返回电机方向
//       * @return true 找到该电机
//       * @return false 未找到（ID不匹配）
//       */
//      bool getMotorDirection(int motor_id, int &direction) const;

//      /**
//       * @brief 更新 index -> model_id 映射
//       * @param index 关节索引
//       * @param model_id 电机ID
//       */
//      void updateMotorModelID(size_t index, int model_id);

//      /**
//       * @brief 根据关节名获取 model_id
//       * @param joint_name 关节名
//       * @param model_id 输出参数
//       * @return true 找到
//       * @return false 未找到
//       */
//      bool getModelIdByJointName(const std::string& joint_name,
//                                 int& model_id) const;

    bool GetJointInfoByName(const std::string& name, JointInfo& out_info);
    bool GetJointInfoByModelID(const int model_id, JointInfo& out_info);
    bool GetJointInfoByIndex(const int index, JointInfo& out_info);
    bool WriteJointInfoByIndex(int index, JointInfo info);

public:
    ThreadSafeData<std::unordered_map<std::string, int>> joint_name_to_model_id;

    _PROPERTY(std::string , Robot_Alarm, "")
    _PROPERTY(std::string , Robot_Heart, "OFF-Line")
    std::vector<ovinf::CsvLogger::Number> dc_datas;
public:
    std::string Serialize();
    void UpdateCmdVel(const geometry_msgs::msg::Twist &msg);
    void UpdateAction(const int msg);
    void StoreRobotData(RobotData &&robot_data);

    void UpdateRobotExternalData(std::vector<ovinf::CsvLogger::Number>);
private:
    void UpdateIMU_Waist(IMUData &imu);
private:
    // 线程安全的数据存储
    ThreadSafeData<std::array<MotorState, MAX_JOINT_NUM>> motor_states_;     // 关节状态数组
    ThreadSafeData<IMUData> imu_data_;                                       // IMU信息
    ThreadSafeData<RobotMessageID> user_command_;                            // 用户指令
    ThreadSafeData<std::array<MotorCommand, MAX_JOINT_NUM>> motor_commands_; // 关节命令数组
    ThreadSafeData<ControlStateMachineID> state_machine_id_;                 // 状态机编号（当前状态，可直接修改以请求状态切换）
    ThreadSafeData<size_t> joint_num_;                                       // 实际关节数量
    ThreadSafeData<VelocityCommand> velocity_command_;                       // 速度指令（线速度和角速度）

    std::array<JointInfo,MAX_JOINT_NUM> motor_models_;
    std::unordered_map<std::string, int> joint_name_to_index;
};

// 全局单例访问宏（前向声明，避免循环依赖）
class DataCenter;
#define DataCenterInstance Sigleton<DataCenter>::Instance()

#endif // DATACENTER_H
