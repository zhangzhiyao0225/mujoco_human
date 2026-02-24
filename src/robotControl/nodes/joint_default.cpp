#include "robotControl/nodes/joint_default.h"
#include "robotControl/data_center/DataCenter.h"
#include "robotControl/state_machine/RobotStateMachine.h"
#include <yaml-cpp/yaml.h>
#include <fstream>
#include <iostream>
#include <cmath>
#include <vector>
#include <string>
#include <thread>
#include <chrono>
#include <map>
#include <sstream>
#include "robotstatustrans.hpp"
#include "LogDefine.h"

// 关节名称到ModelId的映射表（ModelId就是控制层索引）
static const std::map<uint32_t, std::string> MODEL_ID_TO_JOINT_NAME_MAP = {

  {0, "left_hip_pitch_joint"},
  {1, "left_hip_roll_joint"},
  {2, "left_hip_yaw_joint"},
  {3, "left_knee_joint"},
  {4, "left_ankle_pitch_joint"},
  {5, "left_ankle_roll_joint"},
  {6, "right_hip_pitch_joint"},
  {7, "right_hip_roll_joint"},
  {8, "right_hip_yaw_joint"},
  {9, "right_knee_joint"},
  {10, "right_ankle_pitch_joint"},
  {11, "right_ankle_roll_joint"},
  {12,  "waist_joint"},
  {13,  "left_shoulder_pitch_joint"},
  {14,  "left_shoulder_roll_joint"},
  {15,  "left_shoulder_yaw_joint"},
  {16, "left_elbow_pitch_joint"},
  {17, "left_elbow_yaw_joint"},
  {18,  "right_shoulder_pitch_joint"},
  {19,  "right_shoulder_roll_joint"},
  {20,  "right_shoulder_yaw_joint"},
  {21,  "right_elbow_pitch_joint"},
  {22,  "right_elbow_yaw_joint"},
  {23,  "head_joint"}
}
;

JointDefault::JointDefault()
    : IControlState("joint_default")
    , is_first_run_(true)
    , joint_num_(0)
    , flag_finish_(0)
    , positions_valid_(false)
    , safety_check_(true)
    , result_(ruckig::Result::Working)
{
}

void JointDefault::Init(const std::string& config_path)
{
    is_first_run_ = true;
    flag_finish_ = 0;
    positions_valid_ = false;
    safety_check_ = true;
    
    // 等待真实传感器数据传入
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    
    // 从数据中心获取实际关节数量
    joint_num_ = data_center_->getJointNum();
    if (joint_num_ == 0 || joint_num_ > MAX_JOINT_NUM)
    {
        std::cerr << "[JointDefault] 警告：关节数量异常: " << joint_num_ << "，使用默认值" << DEFAULT_JOINT_NUM << std::endl;
        RobotStatusTransInstance->SetRobot_Alarm(" [JointDefault]警告：关节数量异常!");
        joint_num_ = DEFAULT_JOINT_NUM;
    }
    
    // 从数据中心读取当前关节状态
    auto& motor_states_data = data_center_->getMotorStatesData();
    motor_states_data.LockRead();
    auto* current_states = motor_states_data.GetPtr();
    joint_pos_cur_.clear();
    joint_vel_cur_.clear();
    for (size_t i = 0; i < joint_num_; ++i)
    {
        joint_pos_cur_.push_back((*current_states)[i].CurrentPosition());
        joint_vel_cur_.push_back((*current_states)[i].CurrentVelocity());
    }
    motor_states_data.UnlockRead();
    
    // 检查关节位置是否有效（不全为0，即有正常数值传入）
    positions_valid_ = false;
    for (size_t i = 0; i < joint_num_; ++i)
    {
        if (std::abs(joint_pos_cur_[i]) > 1e-6)  // 如果任何一个关节位置不为0（考虑浮点误差）
        {
            positions_valid_ = true;
            break;
        }
    }
    
    if (!positions_valid_)
    {
        std::cout << "[JointDefault] 等待关节位置数据传入（当前所有关节位置为0）..." << std::endl;
    }
    
    // 加载配置文件
    double max_velocity;
    double max_acceleration;
    double max_jerk;
    
    if (!config_path.empty())
    {
        try
        {
            YAML::Node config = YAML::LoadFile(config_path);
            
            // 读取配置参数（不使用默认值，如果缺失则报错）
            if (!config["dt"])
            {
                throw std::runtime_error("配置项缺失: dt");
                RobotStatusTransInstance->SetRobot_Alarm(" [JointDefault]配置项缺失: dt!");
            }
            dt_ = config["dt"].as<double>();
            
            if (!config["duration_start"])
            {
                throw std::runtime_error("配置项缺失: duration_start");
                RobotStatusTransInstance->SetRobot_Alarm(" [JointDefault]配置项缺失: duration_start!");
            }
            duration_start_ = config["duration_start"].as<double>();
            
            if (!config["duration_finish"])
            {
                throw std::runtime_error("配置项缺失: duration_finish");
                RobotStatusTransInstance->SetRobot_Alarm(" [JointDefault]配置项缺失: duration_finish!");
            }
            duration_finish_ = config["duration_finish"].as<double>();
            
            if (!config["projected_gravity_threshold"])
            {
                throw std::runtime_error("配置项缺失: projected_gravity_threshold");
                RobotStatusTransInstance->SetRobot_Alarm(" [JointDefault]配置项缺失: projected_gravity_threshold!");
            }
            projected_gravity_threshold_ = config["projected_gravity_threshold"].as<double>();
            
            if (!config["joint_default_pos_threshold"])
            {
                throw std::runtime_error("配置项缺失: joint_default_pos_threshold");
                RobotStatusTransInstance->SetRobot_Alarm(" [JointDefault]配置项缺失: joint_default_pos_threshold!");
            }
            joint_default_pos_threshold_ = config["joint_default_pos_threshold"].as<double>();
            
            if (!config["max_velocity"])
            {
                throw std::runtime_error("配置项缺失: max_velocity");
                RobotStatusTransInstance->SetRobot_Alarm(" [JointDefault]配置项缺失: max_velocity!");
            }
            max_velocity = config["max_velocity"].as<double>();
            
            if (!config["max_acceleration"])
            {
                throw std::runtime_error("配置项缺失: max_acceleration");
                RobotStatusTransInstance->SetRobot_Alarm(" [JointDefault]配置项缺失: max_acceleration!");
            }
            max_acceleration = config["max_acceleration"].as<double>();
            
            if (!config["max_jerk"])
            {
                throw std::runtime_error("配置项缺失: max_jerk");
                RobotStatusTransInstance->SetRobot_Alarm(" [JointDefault]配置项缺失: max_jerk!");
            }
            max_jerk = config["max_jerk"].as<double>();
            
            // 读取数组配置（必须存在且长度正确）
            auto readArray = [&](const std::string& key, std::vector<double>& vec) {
                if (!config[key] || !config[key].IsSequence())
                {
                    throw std::runtime_error("配置项缺失或类型错误: " + key);
                    RobotStatusTransInstance->SetRobot_Alarm(" [JointDefault]配置项缺失: 配置项缺失或类型错误!");
                }
                vec.clear();
                for (const auto& item : config[key])
                {
                    vec.push_back(item.as<double>());
                }
                if (vec.size() != joint_num_)
                {
                    throw std::runtime_error("配置项 " + key + " 数组长度(" + 
                                            std::to_string(vec.size()) + ") 与关节数量(" + 
                                            std::to_string(joint_num_) + ") 不匹配");
                    RobotStatusTransInstance->SetRobot_Alarm(" [JointDefault]配置项缺失: 关节数量不匹配!");
                }
            };
            
            readArray("joint_default_config_start", joint_default_config_start_);
            readArray("joint_default_config_finish", joint_default_config_finish_);
            readArray("joint_kp", joint_kp_);
            readArray("joint_kd", joint_kd_);
            readArray("joint_default_safety_pos", joint_default_safety_pos_);
            
            std::cout << "[JointDefault] 配置文件加载成功: " << config_path << std::endl;
        }
        catch (const YAML::Exception& e)
        {
            std::cerr << "[JointDefault] YAML解析错误: " << e.what() << std::endl;
            throw std::runtime_error("配置文件解析失败: " + std::string(e.what()));
            RobotStatusTransInstance->SetRobot_Alarm(" [JointDefault]配置项缺失: YAML解析错误!");
        }
        catch (const std::exception& e)
        {
            std::cerr << "[JointDefault] 配置文件解析失败: " << e.what() << std::endl;
            RobotStatusTransInstance->SetRobot_Alarm(" [JointDefault]配置项缺失: 配置文件解析失败!");
            throw;  // 重新抛出异常，让调用者知道初始化失败
        }
    }
    else
    {
        throw std::runtime_error("配置文件路径为空");
    }
    
    // 初始化阶段执行安全检查
    safety_check_ = true;
    
    // 基座姿态检查（通过IMU）
    auto& imu_data_data = data_center_->getIMUDataData();
    imu_data_data.LockRead();
    auto* imu_data = imu_data_data.GetPtr();
    double roll = imu_data->Roll();
    double pitch = imu_data->Pitch();
    double projected_gravity_z = std::cos(roll) * std::cos(pitch);
    imu_data_data.UnlockRead();
    
    double gravity_error = std::abs(projected_gravity_z - 1.0);
    if (gravity_error > projected_gravity_threshold_)
    {
        safety_check_ = false;
        std::cerr << "[JointDefault] 初始化安全检查失败 - 基座姿态异常 (Roll: " << roll
                  << ", Pitch: " << pitch
                  << ", 投影重力误差: " << gravity_error
                  << ", 阈值: " << projected_gravity_threshold_ << ")" << std::endl;
        RobotStatusTransInstance->SetRobot_Alarm(" [JointDefault]初始化安全检查失败: 基座姿态异常!");
    }
    
    // 关节位置检查
    auto& motor_states_data_check = data_center_->getMotorStatesData();
    motor_states_data_check.LockRead();
    auto* current_states_check = motor_states_data_check.GetPtr();
    
    for (size_t i = 0; i < joint_num_; ++i)
    {
        double pos_error = std::abs(joint_pos_cur_[i] - joint_default_safety_pos_[i]);
        if (pos_error > joint_default_pos_threshold_)
        {
            safety_check_ = false;
            
            // 获取关节的详细信息（ModelId就是索引i）
            uint32_t model_id = static_cast<uint32_t>(i);
            uint32_t can_id = (*current_states_check)[i].CanId();  // 从DataCenter读取CanId
            std::string joint_name = "Unknown";
            auto it = MODEL_ID_TO_JOINT_NAME_MAP.find(model_id);
            if (it != MODEL_ID_TO_JOINT_NAME_MAP.end())
            {
                joint_name = it->second;
            }
            
            std::cerr << "[JointDefault] 初始化安全检查失败 - 关节位置异常" << std::endl;
            std::cerr << "  关节名称: " << joint_name << std::endl;
            std::cerr << "  ModelId: " << model_id << " (控制层索引)" << std::endl;
            std::cerr << "  CanId: " << can_id << " (底层ID，从DataCenter[ModelId].CanId()读取)" << std::endl;
            std::cerr << "  当前位置: " << joint_pos_cur_[i] << std::endl;
            std::cerr << "  安全位置: " << joint_default_safety_pos_[i] << std::endl;
            std::cerr << "  误差: " << pos_error << std::endl;
            std::cerr << "  阈值: " << joint_default_pos_threshold_ << std::endl;
            std::ostringstream oss;
            oss << "[JointDefault][INIT_SAFETY_FAIL] " << "  joint_name: " << joint_name << "初始化安全检查失败 - 关节位置异常\n"  << "\n";

            std::string alarm_msg = oss.str();
            RobotStatusTransInstance->SetRobot_Alarm(alarm_msg);
        }
    }
    
    motor_states_data_check.UnlockRead();
    
    if (!safety_check_)
    {
        std::cerr << "[JointDefault] 初始化安全检查未通过，立即切换至passive模式" << std::endl;
        // 只更新数据中心的state_machine_id，让状态机在下一个run()周期自动切换
        // 不要在这里调用switchToState，因为当前还在switchToState(DEFAULT)的执行过程中
        if (data_center_)
        {
            data_center_->updateStateMachineID(ControlStateMachineID::PASSIVE);
        }
        // 抛出异常，阻止switchToState继续执行并更新数据中心为DEFAULT
        throw std::runtime_error("安全检查未通过，无法初始化DEFAULT状态");
    }
    
    // 初始化Ruckig轨迹规划器
    joint_acc_cur_.resize(joint_num_, 0.0);
    joint_zero_cmd_.resize(joint_num_, 0.0);
    // 将关节命令位置初始化为当前关节位置，避免第一次输出时发送0位置导致突然跳动
    joint_pos_cmd_ = joint_pos_cur_;
    
    ruckig_ = std::make_shared<ruckig::Ruckig<ruckig::DynamicDOFs>>(joint_num_, dt_);
    input_ = std::make_shared<ruckig::InputParameter<ruckig::DynamicDOFs>>(joint_num_);
    output_ = std::make_shared<ruckig::OutputParameter<ruckig::DynamicDOFs>>(joint_num_);
    
    std::vector<double> max_velocity_vec(joint_num_, max_velocity);
    std::vector<double> max_acceleration_vec(joint_num_, max_acceleration);
    std::vector<double> max_jerk_vec(joint_num_, max_jerk);
    
    input_->current_position = joint_pos_cur_;
    input_->current_velocity = joint_vel_cur_;
    input_->current_acceleration = joint_acc_cur_;
    input_->target_position = joint_default_config_start_;
    input_->target_velocity = joint_zero_cmd_;
    input_->target_acceleration = joint_zero_cmd_;
    input_->max_velocity = max_velocity_vec;
    input_->max_acceleration = max_acceleration_vec;
    input_->max_jerk = max_jerk_vec;
    
    result_ = ruckig::Result::Working;
    
    std::cout << "[JointDefault] 初始化完成，关节数量: " << joint_num_ << std::endl;
}

void JointDefault::Execute()
{
   joint_pos_cmd_ = joint_default_config_finish_;   // 或 joint_default_config_finish_
   return ;
    // 如果位置还没有效，先检查当前位置是否已经有效
    if (!positions_valid_)
    {
        // 从数据中心读取当前关节状态
        auto& motor_states_data = data_center_->getMotorStatesData();
        motor_states_data.LockRead();
        auto* current_states = motor_states_data.GetPtr();
        
        // 检查是否有非零位置
        bool has_valid_position = false;
//         for (size_t i = 0; i < joint_num_; ++i)
//         {
//             double pos = (*current_states)[i].CurrentPosition();
//             if (std::abs(pos) > 1e-6)  // 如果任何一个关节位置不为0
//             {
                has_valid_position = true;
//                 break;
//             }
//         }
        motor_states_data.UnlockRead();
        
        if (has_valid_position)
        {
            // 位置有效，重新读取所有关节状态并初始化轨迹规划
            positions_valid_ = true;
            motor_states_data.LockRead();
            joint_pos_cur_.clear();
            joint_vel_cur_.clear();
            for (size_t i = 0; i < joint_num_; ++i)
            {
                joint_pos_cur_.push_back((*current_states)[i].CurrentPosition());
                joint_vel_cur_.push_back((*current_states)[i].CurrentVelocity());
            }
            motor_states_data.UnlockRead();
            
            // 更新关节命令位置为当前位置
            joint_pos_cmd_ = joint_pos_cur_;
            
            // 重新初始化Ruckig轨迹规划器
            input_->current_position = joint_pos_cur_;
            input_->current_velocity = joint_vel_cur_;
            input_->current_acceleration = joint_acc_cur_;
            input_->target_position = joint_default_config_start_;
            input_->target_velocity = joint_zero_cmd_;
            input_->target_acceleration = joint_zero_cmd_;
            
            result_ = ruckig::Result::Working;
            flag_finish_ = 0;
            
            std::cout << "[JointDefault] 检测到有效关节位置，开始复位过程" << std::endl;
        }
        else
        {
            std::cout << "[JointDefault] 关节位置仍然无效，保持当前位置命令不变" << std::endl;
            // 位置仍然无效，保持当前位置命令不变
            return;
        }
    }
    
    // 位置有效后，执行正常的轨迹规划
    if (flag_finish_ < 2)
    {
        result_ = ruckig_->update(*input_, *output_);
        if (result_ == ruckig::Result::Working)
        {
            output_->pass_to_input(*input_);
            joint_pos_cmd_ = output_->new_position;
        }
        else if (result_ == ruckig::Result::Finished && flag_finish_ == 0)
        {
            flag_finish_ = 1;
            output_->pass_to_input(*input_);
            input_->target_position = joint_default_config_finish_;
        }
        else if (result_ == ruckig::Result::Finished && flag_finish_ == 1)
        {
            output_->pass_to_input(*input_);
            flag_finish_ = 2;
            if (is_first_run_)
            {
                is_first_run_ = false;
                std::cout << "[JointDefault] 首次运行完成，已到达站立姿态" << std::endl;
            }
        }

    }
}

void JointDefault::Output()
{
    auto& motor_commands_data = data_center_->getMotorCommandsData();
    motor_commands_data.LockWrite();
    auto* motor_commands_ptr = motor_commands_data.GetPtr();
    
    // 如果位置还没有效，从数据中心读取当前位置并保持，避免发送0位置命令
    if (!positions_valid_)
    {
        auto& motor_states_data = data_center_->getMotorStatesData();
        motor_states_data.LockRead();
        auto* current_states = motor_states_data.GetPtr();
        
        for (size_t i = 0; i < joint_num_; ++i)
        {
            // 使用当前位置作为目标位置，保持当前位置不变
            double current_pos = (*current_states)[i].CurrentPosition();
            (*motor_commands_ptr)[i].ModelId(i);
            (*motor_commands_ptr)[i].TargetPosition(current_pos);
            (*motor_commands_ptr)[i].TargetVelocity(0.0);
            (*motor_commands_ptr)[i].TargetCurrent(0.0);
            (*motor_commands_ptr)[i].Kp(joint_kp_[i]);
            (*motor_commands_ptr)[i].Kd(joint_kd_[i]);
            (*motor_commands_ptr)[i].enable(true);
            (*motor_commands_ptr)[i].mode(0);
        }
        
        motor_states_data.UnlockRead();
    }
    else
    {
        static int send_cnt = 0;
        if (send_cnt < 200)
        {
            std::cout << "[JointDefault][SEND] step=" << send_cnt << std::endl;
            for (size_t i = 0; i < joint_num_; ++i)
            {
                std::cout
                    << "  ModelId=" << i
                    << " target=" << joint_pos_cmd_[i]
                    << " kp=" << joint_kp_[i]
                    << " kd=" << joint_kd_[i]
                    << std::endl;
            }
            send_cnt++;
        }

        // 位置有效，使用轨迹规划生成的命令位置
        for (size_t i = 0; i < joint_num_; ++i)
        {
            (*motor_commands_ptr)[i].ModelId(i);
            (*motor_commands_ptr)[i].TargetPosition(joint_pos_cmd_[i]);
            (*motor_commands_ptr)[i].TargetVelocity(0.0);
            (*motor_commands_ptr)[i].TargetCurrent(0.0);
            (*motor_commands_ptr)[i].Kp(joint_kp_[i]);
            (*motor_commands_ptr)[i].Kd(joint_kd_[i]);
            (*motor_commands_ptr)[i].enable(true);
            (*motor_commands_ptr)[i].mode(0);
        }
    }
    
    motor_commands_data.UnlockWrite();
}


