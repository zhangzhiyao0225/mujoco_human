#pragma once

#include "robotControl/state_machine/IControlState.h"
#include "robotdds/RobotData.h"
#include "robotdds/RobotRecvData.h"
#include <array>
#include <vector>
#include <string>
#include <memory>
#include <ruckig/ruckig.hpp>

/**
 * @brief Down 控制状态节点
 * 
 * 下蹲模式：机器人下蹲姿态
 */
class JointDown : public IControlState
{
public:
    JointDown();
    ~JointDown() override = default;

    void Init(const std::string& config_path) override;
    void Execute() override;
    void Output() override;

private:
    bool is_first_run_;
    size_t joint_num_;
    
    // 轨迹规划相关
    std::vector<double> joint_pos_cmd_;
    std::vector<double> joint_pos_cur_;
    std::vector<double> joint_zero_cmd_;
    std::vector<double> joint_down_config_;
    std::vector<double> joint_kp_;
    std::vector<double> joint_kd_;
    
    // Ruckig轨迹规划器
    std::shared_ptr<ruckig::Ruckig<ruckig::DynamicDOFs>> ruckig_;
    std::shared_ptr<ruckig::InputParameter<ruckig::DynamicDOFs>> input_;
    std::shared_ptr<ruckig::OutputParameter<ruckig::DynamicDOFs>> output_;
    ruckig::Result result_;
    std::vector<double> joint_vel_cur_;
    std::vector<double> joint_acc_cur_;
    
    // 轨迹规划参数
    double duration_;
    double dt_;
    double max_velocity_;      // 保存配置参数，用于延迟初始化
    double max_acceleration_;  // 保存配置参数，用于延迟初始化
    double max_jerk_;          // 保存配置参数，用于延迟初始化
    
    // 状态跟踪
    int flag_finish_;
    bool positions_valid_;  // 关节位置是否有效（不全为0）
};
