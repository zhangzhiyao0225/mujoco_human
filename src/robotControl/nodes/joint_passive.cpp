#include "robotControl/nodes/joint_passive.h"
#include "robotControl/data_center/DataCenter.h"
#include <yaml-cpp/yaml.h>
#include <fstream>
#include <iostream>
#include <array>
#include "robotstatustrans.hpp"
#include "LogDefine.h"

JointPassive::JointPassive()
    : IControlState("joint_passive")
    , is_first_run_(true)
    , joint_num_(0)  // 将在 Init 时从数据中心获取
{
}

void JointPassive::Init(const std::string& config_path)
{
    is_first_run_ = true;
    
    // 从数据中心获取实际关节数量
    joint_num_ = data_center_->getJointNum();
    if (joint_num_ == 0 || joint_num_ > MAX_JOINT_NUM)
    {
        std::cerr << "[JointPassive] 警告：关节数量异常: " << joint_num_ << "，使用默认值" << DEFAULT_JOINT_NUM << std::endl;
        RobotStatusTransInstance->SetRobot_Alarm("[JointPassive] 警告：关节数量异常!");
        joint_num_ = DEFAULT_JOINT_NUM;
    }
    
    // 加载配置文件
    joint_kd_.clear();
    joint_kd_.resize(joint_num_, DEFAULT_KD);  // 根据实际关节数量初始化
    
    if (!config_path.empty())
    {
        try
        {
            YAML::Node config = YAML::LoadFile(config_path);
            
            // 读取 joint_kd 配置
            if (config["joint_kd"] && config["joint_kd"].IsSequence())
            {
                joint_kd_.clear();
                for (const auto& kd : config["joint_kd"])
                {
                    joint_kd_.push_back(kd.as<double>());
                }
                
                // 确保有 joint_num_ 个值
                if (joint_kd_.size() < joint_num_)
                {
                    joint_kd_.resize(joint_num_, DEFAULT_KD);
                }
                else if (joint_kd_.size() > joint_num_)
                {
                    joint_kd_.resize(joint_num_);
                }
            }
            
            std::cout << "[JointPassive] 配置文件加载成功: " << config_path << std::endl;
        }
        catch (const YAML::Exception& e)
        {
            std::cerr << "[JointPassive] YAML解析错误: " << e.what() << std::endl;
            RobotStatusTransInstance->SetRobot_Alarm("[JointPassive] YAML解析错误!");
            std::cerr << "[JointPassive] 使用默认配置" << std::endl;
        }
        catch (const std::exception& e)
        {
            std::cerr << "[JointPassive] 配置文件解析失败: " << e.what() << std::endl;
            RobotStatusTransInstance->SetRobot_Alarm("[JointPassive] 配置文件解析失败!");
            std::cerr << "[JointPassive] 使用默认配置" << std::endl;
        }
    }
    
    // 设置关节命令：保持当前位置，设置阻尼
    // 先读取状态数据，释放读锁后再写入命令（避免同时持有两个锁）
    auto& motor_states_data = data_center_->getMotorStatesData();
    auto& motor_commands_data = data_center_->getMotorCommandsData();
    
    // 读取当前状态
    motor_states_data.LockRead();
    auto* current_states = motor_states_data.GetPtr();
    std::array<double, MAX_JOINT_NUM> current_positions;
    for (size_t i = 0; i < joint_num_; ++i)
    {
        current_positions[i] = (*current_states)[i].CurrentPosition();
    }
    motor_states_data.UnlockRead();
    
    // 写入命令数据
    motor_commands_data.LockWrite();
    auto* motor_commands_ptr = motor_commands_data.GetPtr();
    
    for (size_t i = 0; i < joint_num_; ++i)
    {
        // 保持当前位置
        (*motor_commands_ptr)[i].TargetPosition(current_positions[i]);
        (*motor_commands_ptr)[i].TargetVelocity(0.0);
        (*motor_commands_ptr)[i].TargetCurrent(0.0);
        (*motor_commands_ptr)[i].Kp(0.0);  // 位置控制增益为0
        (*motor_commands_ptr)[i].Kd(joint_kd_[i]);  // 使用配置的阻尼值
        (*motor_commands_ptr)[i].enable(true);  // 使能
        (*motor_commands_ptr)[i].mode(0);
    }
    
    motor_commands_data.UnlockWrite();
}

void JointPassive::Execute()
{
    // Passive 模式：实时跟随当前位置，设置阻尼
    // 这里可以添加额外的逻辑，比如位置滤波等
}

void JointPassive::Output()
{
    // Passive 模式：实时更新目标位置为当前位置，保持阻尼控制
    // 先读取状态数据，释放读锁后再写入命令（避免同时持有两个锁）
    auto& motor_states_data = data_center_->getMotorStatesData();
    auto& motor_commands_data = data_center_->getMotorCommandsData();
    
    // 读取当前状态
    motor_states_data.LockRead();
    auto* current_states = motor_states_data.GetPtr();
    std::array<double, MAX_JOINT_NUM> current_positions;
    for (size_t i = 0; i < joint_num_; ++i)
    {
        current_positions[i] = (*current_states)[i].CurrentPosition();
    }
    motor_states_data.UnlockRead();
    
    // 写入命令数据
    motor_commands_data.LockWrite();
    auto* motor_commands_ptr = motor_commands_data.GetPtr();
    
    for (size_t i = 0; i < joint_num_; ++i)
    {
        // 实时跟随当前位置
        (*motor_commands_ptr)[i].ModelId(i);
        (*motor_commands_ptr)[i].TargetPosition(current_positions[i]);
        (*motor_commands_ptr)[i].TargetVelocity(0.0);
        (*motor_commands_ptr)[i].TargetCurrent(0.0);
        (*motor_commands_ptr)[i].Kp(0.0);  // 位置控制增益为0
        (*motor_commands_ptr)[i].Kd(joint_kd_[i]);  // 使用配置的阻尼值
        (*motor_commands_ptr)[i].enable(true);  // 使能
        (*motor_commands_ptr)[i].mode(0);
    }
    
    motor_commands_data.UnlockWrite();
    
    // 首次运行后标记
    if (is_first_run_)
    {
        is_first_run_ = false;
        std::cout << "[JointPassive] 首次运行完成，关节数量: " << joint_num_ << std::endl;
    }
}


void JointPassive::AfterExit()
{
    // 退出后清理
    std::cout << "[JointPassive] 退出 Passive 模式" << std::endl;
}
