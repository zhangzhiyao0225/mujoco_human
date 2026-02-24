#pragma once

#include "robotControl/state_machine/IControlState.h"
#include "robotdds/RobotData.h"
#include "robotdds/RobotRecvData.h"
#include <array>
#include <vector>
#include <string>

/**
 * @brief Passive 控制状态节点
 * 
 * 被动模式：保持当前关节位置，设置较低的阻尼
 */
class JointPassive : public IControlState
{
public:
    JointPassive();
    ~JointPassive() override = default;

    void Init(const std::string& config_path) override;
    void Execute() override;
    void Output() override;
    void AfterExit() override;

private:
    bool is_first_run_;  // 是否首次运行
    
    // 关节数据
    size_t joint_num_;  // 关节数量（从数据中心获取）
    
    // 配置参数
    std::vector<double> joint_kd_;  // 阻尼系数（从配置文件读取）
    
};
