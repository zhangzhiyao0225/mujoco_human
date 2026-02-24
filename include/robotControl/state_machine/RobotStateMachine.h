#pragma once

#include "robotControl/data_center/DataCenter.h"
#include "BusMessage/RobotCommandID.h"
#include <memory>
#include <unordered_map>
#include <string>

// 前向声明
class IControlState;

/**
 * @brief 状态机管理器
 * 
 * 负责管理所有控制状态，处理状态切换逻辑
 */
class RobotStateMachine
{
public:
    RobotStateMachine();
    ~RobotStateMachine() = default;

    /**
     * @brief 注册状态
     * @param state_id 状态ID
     * @param state 状态对象指针
     */
    void registerState(ControlStateMachineID state_id, std::shared_ptr<IControlState> state);

    /**
     * @brief 初始化状态机
     * @param config_dir 配置文件目录路径（如 "../config/robot_control/"）
     */
    void initialize(const std::string& config_dir);

    /**
     * @brief 切换到指定状态
     * @param target_state_id 目标状态ID
     * @return true 如果切换成功，false 如果切换失败
     */
    bool switchToState(ControlStateMachineID target_state_id);

    /**
     * @brief 获取当前状态ID
     */
    ControlStateMachineID getCurrentStateID() const;

    /**
     * @brief 获取当前状态名称
     */
    std::string getCurrentStateName() const;

    /**
     * @brief 运行状态机（每周期调用）
     * 执行当前状态的 Execute() 和 Output() 方法
     */
    void run();

    /**
     * @brief 检查是否可以切换到目标状态
     * @param target_state_id 目标状态ID
     * @return true 如果可以切换，false 如果不可以
     */
    bool canSwitchTo(ControlStateMachineID target_state_id) const;

    /**
     * @brief 获取状态名称
     * @param state_id 状态ID
     * @return 状态名称
     */
    std::string getStateName(ControlStateMachineID state_id) const;

    /**
     * @brief 用户指令到状态ID的映射
     * @param command 用户指令
     * @return 对应的状态ID，如果指令不触发状态切换则返回 INVALID
     */
    ControlStateMachineID mapCommandToState(RobotMessageID command) const;

    /**
     * @brief 从 YAML 文件中读取 joint_map，并更新电机方向
     * @param yaml_path YAML 配置文件路径
     */
    void loadMotorDirectionFromYamlFile(const std::string& yaml_path);
    
private:
    /**
     * @brief 获取状态对应的配置文件路径
     * @param state_id 状态ID
     * @return 配置文件路径
     */
    std::string getConfigPath(ControlStateMachineID state_id, const std::string& config_dir) const;

private:
    std::unordered_map<ControlStateMachineID, std::shared_ptr<IControlState>> states_;  // 状态映射表
    ControlStateMachineID current_state_id_;  // 当前状态ID
    std::string config_dir_;  // 配置文件目录
};

// 全局单例访问宏
#include "Sigleton.h"
#define RobotStateMachineInstance Sigleton<RobotStateMachine>::Instance()
