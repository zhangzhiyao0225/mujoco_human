#include "robotControl/nodes/joint_down.h"
#include "robotControl/data_center/DataCenter.h"
#include <yaml-cpp/yaml.h>
#include <fstream>
#include <iostream>
#include <cmath>

JointDown::JointDown()
    : IControlState("joint_down")
    , is_first_run_(true)
    , joint_num_(0)
    , flag_finish_(0)
    , positions_valid_(false)
    , result_(ruckig::Result::Working)
{
}

void JointDown::Init(const std::string& config_path)
{
    is_first_run_ = true;
    flag_finish_ = 0;
    positions_valid_ = false;
    
    // 从数据中心获取实际关节数量
    joint_num_ = data_center_->getJointNum();
    if (joint_num_ == 0 || joint_num_ > MAX_JOINT_NUM)
    {
        std::cerr << "[JointDown] 警告：关节数量异常: " << joint_num_ << "，使用默认值" << DEFAULT_JOINT_NUM << std::endl;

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
        std::cout << "[JointDown] 警告：当前所有关节位置为0，等待关节位置数据传入..." << std::endl;
    }
    
    // 加载配置文件
    double max_velocity = 3.0;
    double max_acceleration = 3.0;
    double max_jerk = 4.0;
    
    if (!config_path.empty())
    {
        try
        {
            YAML::Node config = YAML::LoadFile(config_path);
            
            // 读取配置参数
            dt_ = config["dt"].as<double>(0.002);
            duration_ = config["duration"].as<double>(2.0);
            max_velocity = config["max_velocity"].as<double>(3.0);
            max_acceleration = config["max_acceleration"].as<double>(3.0);
            max_jerk = config["max_jerk"].as<double>(4.0);
            
            // 保存配置参数，用于延迟初始化
            max_velocity_ = max_velocity;
            max_acceleration_ = max_acceleration;
            max_jerk_ = max_jerk;
            
            // 读取数组配置（必须存在且长度正确）
            auto readArray = [&](const std::string& key, std::vector<double>& vec) {
                if (!config[key] || !config[key].IsSequence())
                {
                    throw std::runtime_error("配置项缺失或类型错误: " + key);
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
                }
            };
            
            readArray("joint_down_config", joint_down_config_);
            readArray("joint_kp", joint_kp_);
            readArray("joint_kd", joint_kd_);
            
            std::cout << "[JointDown] 配置文件加载成功: " << config_path << std::endl;
        }
        catch (const YAML::Exception& e)
        {
            std::cerr << "[JointDown] YAML解析错误: " << e.what() << std::endl;
            throw std::runtime_error("配置文件解析失败: " + std::string(e.what()));
        }
        catch (const std::exception& e)
        {
            std::cerr << "[JointDown] 配置文件解析失败: " << e.what() << std::endl;
            throw;
        }
    }
    else
    {
        throw std::runtime_error("配置文件路径为空");
    }
    
    // 初始化基础数据结构
    joint_acc_cur_.resize(joint_num_, 0.0);
    joint_zero_cmd_.resize(joint_num_, 0.0);
    // 初始命令位置以当前关节实际位置为准，避免输出0姿态
    joint_pos_cmd_ = joint_pos_cur_;
    
    // 只有在位置有效时才初始化Ruckig轨迹规划器
    if (positions_valid_)
    {
        ruckig_ = std::make_shared<ruckig::Ruckig<ruckig::DynamicDOFs>>(joint_num_, dt_);
        input_ = std::make_shared<ruckig::InputParameter<ruckig::DynamicDOFs>>(joint_num_);
        output_ = std::make_shared<ruckig::OutputParameter<ruckig::DynamicDOFs>>(joint_num_);
        
        std::vector<double> max_velocity_vec(joint_num_, max_velocity);
        std::vector<double> max_acceleration_vec(joint_num_, max_acceleration);
        std::vector<double> max_jerk_vec(joint_num_, max_jerk);
        
        input_->current_position = joint_pos_cur_;
        input_->current_velocity = joint_vel_cur_;
        input_->current_acceleration = joint_acc_cur_;
        input_->target_position = joint_down_config_;
        input_->target_velocity = joint_zero_cmd_;
        input_->target_acceleration = joint_zero_cmd_;
        input_->max_velocity = max_velocity_vec;
        input_->max_acceleration = max_acceleration_vec;
        input_->max_jerk = max_jerk_vec;
        input_->minimum_duration = duration_;
        
        result_ = ruckig::Result::Working;
        
        std::cout << "[JointDown] 初始化完成，关节数量: " << joint_num_ << "，位置有效，已初始化轨迹规划器" << std::endl;
    }
    else
    {
        // 位置无效时，不初始化Ruckig，等待Execute中检测到有效位置后再初始化
        ruckig_.reset();
        input_.reset();
        output_.reset();
        result_ = ruckig::Result::Error;
        
        std::cout << "[JointDown] 初始化完成，关节数量: " << joint_num_ << "，位置无效，等待有效位置数据" << std::endl;
    }
}

void JointDown::Execute()
{
    // 如果位置还没有效，先检查当前位置是否已经有效
    if (!positions_valid_)
    {
        // 从数据中心读取当前关节状态
        auto& motor_states_data = data_center_->getMotorStatesData();
        motor_states_data.LockRead();
        auto* current_states = motor_states_data.GetPtr();
        
        // 检查是否有非零位置
        bool has_valid_position = false;
        for (size_t i = 0; i < joint_num_; ++i)
        {
            double pos = (*current_states)[i].CurrentPosition();
            if (std::abs(pos) > 1e-6)  // 如果任何一个关节位置不为0
            {
                has_valid_position = true;
                break;
            }
        }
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
            
            // 更新关节命令位置为当前位置，避免突然跳动
            joint_pos_cmd_ = joint_pos_cur_;
            
            // 如果Ruckig还未初始化，现在初始化它
            if (!ruckig_)
            {
                ruckig_ = std::make_shared<ruckig::Ruckig<ruckig::DynamicDOFs>>(joint_num_, dt_);
                input_ = std::make_shared<ruckig::InputParameter<ruckig::DynamicDOFs>>(joint_num_);
                output_ = std::make_shared<ruckig::OutputParameter<ruckig::DynamicDOFs>>(joint_num_);
                
                // 使用Init中保存的配置参数
                std::vector<double> max_velocity_vec(joint_num_, max_velocity_);
                std::vector<double> max_acceleration_vec(joint_num_, max_acceleration_);
                std::vector<double> max_jerk_vec(joint_num_, max_jerk_);
                
                input_->max_velocity = max_velocity_vec;
                input_->max_acceleration = max_acceleration_vec;
                input_->max_jerk = max_jerk_vec;
                input_->minimum_duration = duration_;
            }
            
            // 设置轨迹规划参数
            input_->current_position = joint_pos_cur_;
            input_->current_velocity = joint_vel_cur_;
            input_->current_acceleration = joint_acc_cur_;
            input_->target_position = joint_down_config_;
            input_->target_velocity = joint_zero_cmd_;
            input_->target_acceleration = joint_zero_cmd_;
            
            // 重置规划器状态
            result_ = ruckig::Result::Working;
            flag_finish_ = 0;
            
            std::cout << "[JointDown] 关节位置数据已传入，开始轨迹规划" << std::endl;
        }
        else
        {
            // 位置仍然无效，保持当前命令位置不变（使用初始读取的位置，即使为0）
            // 不执行轨迹规划，避免从0位置突然跳到目标位置
            return;
        }
    }
    
    // 位置有效后，执行正常的轨迹规划
    if (flag_finish_ < 1)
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
            if (is_first_run_)
            {
                is_first_run_ = false;
                std::cout << "[JointDown] 首次运行完成，已到达下蹲姿态" << std::endl;
            }
        }
    }
}

void JointDown::Output()
{
    auto& motor_commands_data = data_center_->getMotorCommandsData();
    motor_commands_data.LockWrite();
    auto* motor_commands_ptr = motor_commands_data.GetPtr();
    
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
    
    motor_commands_data.UnlockWrite();
}

