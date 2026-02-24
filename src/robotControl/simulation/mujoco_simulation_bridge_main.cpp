#include "robotControl/simulation/MujocoSimulationBridge.h"
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <array>
#include <cstdint>
#include <signal.h>

// 全局变量用于信号处理
MujocoSimulationBridge* g_bridge = nullptr;

void signalHandler(int signum)
{
    std::cout << "\n接收到信号 " << signum << "，正在关闭仿真桥接节点..." << std::endl;
    if (g_bridge)
    {
        g_bridge->stop();
    }
    exit(signum);
}
constexpr size_t MOTOR_NUM = 24;  // 电机数量

/**
 * @brief 默认关节配置 (huahui_v1d2)
 * 
 * 数组索引 = 底层顺序索引 (0-11)
 * 数组值 = MuJoCo关节名称
 * 
 * 底层顺序：FR(右前), FL(左前), RR(右后), RL(左后)
 * 索引0-2: FR_hip, FR_thigh, FR_calf (底层CAN编号0-2)
 * 索引3-5: FL_hip, FL_thigh, FL_calf (底层CAN编号3-5)
 * 索引6-8: RR_hip, RR_thigh, RR_calf (底层CAN编号6-8)
 * 索引9-11: RL_hip, RL_thigh, RL_calf (底层CAN编号9-11)
 */
const std::array<const char*, MOTOR_NUM> JOINT_NAMES = {

  "left_hip_pitch_joint",
  "left_hip_roll_joint",
  "left_hip_yaw_joint",
  "left_knee_joint",
  "left_ankle_pitch_joint",
  "left_ankle_roll_joint",
  
  "right_hip_pitch_joint",
  "right_hip_roll_joint",
  "right_hip_yaw_joint",
  "right_knee_joint",
  "right_ankle_pitch_joint",
  "right_ankle_roll_joint",
  
  "waist_joint",
  "left_shoulder_pitch_joint",
  "left_shoulder_roll_joint",
  "left_shoulder_yaw_joint",
  "left_elbow_pitch_joint",
  "left_elbow_yaw_joint",
  "right_shoulder_pitch_joint",
  "right_shoulder_roll_joint",
  "right_shoulder_yaw_joint",
  "right_elbow_pitch_joint",
  "right_elbow_yaw_joint",
  "head_joint"
};

/**
 * @brief ModelId序列 (控制层顺序)
 * 
 * 数组索引 = 控制层顺序索引 (发送时的索引，0-11)
 * 数组值 = 底层CAN编号
 */
const std::array<size_t, MOTOR_NUM> BOTTOM_TO_CONTROL_MAP = {
    0,   // upper-body
    1,     //head
    // right arm
    2,   // right-shoulder-pitch
    3,   // right-shoulder-roll
    4,   // right-shoulder-yaw
    5,   // right-elbow-pitch
    6,   // right-elbow-yaw
        // left arm
    7,   // left-shoulder-pitch
    8,   // left-shoulder-roll
    9,   // left-shoulder-yaw
    10,  // left-elbow-pitch
    11,  // left-elbow-yaw
    // right leg
    12,  // right-hip-pitch
    13,  // right-hip-roll
    14,  // right-hip-yaw
    15,  // right-knee
    16,  // right-ankle-pitch
    17,  // right-ankle-roll
    // left leg
    18,  // left-hip-pitch
    19,  // left-hip-roll
    20,  // left-hip-yaw
    21,  // left-knee
    22,  // left-ankle-pitch
    23   // left-ankle-roll
};

/**
 * @brief 创建默认的关节名称映射 (MuJoCo关节名 -> 驱动索引)
 */
std::map<std::string, size_t> createDefaultJointMapping()
{
    std::map<std::string, size_t> mapping;
    for (size_t i = 0; i < JOINT_NAMES.size(); ++i)
    {
        mapping[JOINT_NAMES[i]] = i;
    }
    return mapping;
}

/**
 * @brief 创建默认的执行器名称映射 (驱动索引 -> MuJoCo关节名)
 */
std::map<size_t, std::string> createDefaultActuatorMapping()
{
    std::map<size_t, std::string> mapping;
    for (size_t i = 0; i < JOINT_NAMES.size(); ++i)
    {
        mapping[i] = JOINT_NAMES[i];
    }
    return mapping;
}

/**
 * @brief 按照底层顺序返回ModelId序列
 * 
 * 返回的数组索引对应底层顺序索引（FR, FL, RR, RL）
 * 数组值对应控制层的ModelId（ModelId就是控制层索引，它们是一样的）
 * 
 * 映射逻辑：
 * 底层索引 -> 控制层索引（通过BOTTOM_TO_CONTROL_MAP）
 * ModelId = 控制层索引
 */
std::vector<uint32_t> createDefaultModelIdSequence()
{
    std::vector<uint32_t> model_ids(MOTOR_NUM);
    for (size_t bottom_idx = 0; bottom_idx < MOTOR_NUM; ++bottom_idx)
    {
        // 底层索引 -> 控制层索引 -> ModelId（ModelId就是控制层索引）
        size_t control_idx = BOTTOM_TO_CONTROL_MAP[bottom_idx];
        model_ids[bottom_idx] = static_cast<uint32_t>(control_idx);
    }
    return model_ids;
}

int main(int argc, char** argv)
{
    std::cout << "========================================" << std::endl;
    std::cout << "MuJoCo仿真桥接节点" << std::endl;
    std::cout << "========================================" << std::endl;
    
    // 注册信号处理
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);
    
    // 创建仿真桥接节点
    MujocoSimulationBridge bridge;
    g_bridge = &bridge;
    
    // 创建关节和执行器映射
    auto joint_mapping = createDefaultJointMapping();
    auto actuator_mapping = createDefaultActuatorMapping();
    
    // 初始化桥接节点
    auto model_id_sequence = createDefaultModelIdSequence();
    
    bridge.initialize(joint_mapping, actuator_mapping, model_id_sequence);
    
    std::cout << "[主程序] 初始化完成，开始运行..." << std::endl;
    std::cout << "[主程序] 订阅ROS2话题: joint_states, imu_data" << std::endl;
    std::cout << "[主程序] 发布ROS2话题: actuators_cmds" << std::endl;
    std::cout << "[主程序] 订阅DDS话题: RobotControlCommandTopic" << std::endl;
    std::cout << "[主程序] 发布DDS话题: RobotDataTopic" << std::endl;
    std::cout << "========================================" << std::endl;
    
    // 运行节点（阻塞）
    bridge.run();
    
    std::cout << "[主程序] 节点已退出" << std::endl;
    return 0;
}

