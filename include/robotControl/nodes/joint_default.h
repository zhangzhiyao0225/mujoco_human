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
 * @brief Default 控制状态节点
 * 
 * 默认模式：从passive状态站起，并保持站立状态
 */
class JointDefault : public IControlState
{
public:
    JointDefault();
    ~JointDefault() override = default;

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
    std::vector<double> joint_default_config_start_;
    std::vector<double> joint_default_config_finish_;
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
    double duration_start_;
    double duration_finish_;
    double dt_;
    
    // 状态跟踪
    int flag_finish_;
    bool positions_valid_;
    
    // 安全检查
    bool safety_check_;
    double projected_gravity_threshold_;
    double joint_default_pos_threshold_;
    std::vector<double> joint_default_safety_pos_;
};
