#warning "OPENED FROM VSCODE"

#include "robotControl/state_machine/RobotStateMachine.h"
#include "robotControl/state_machine/IControlState.h"
#include "robotControl/data_center/DataCenter.h"
#include "Sigleton.h"
#include <iostream>
#include <filesystem>
#include <yaml-cpp/yaml.h>
#include "controller/controller_base.hpp"

RobotStateMachine::RobotStateMachine()
    : current_state_id_(ControlStateMachineID::INVALID)
{
}

void RobotStateMachine::registerState(ControlStateMachineID state_id, std::shared_ptr<IControlState> state)
{
    states_[state_id] = state;
}

void RobotStateMachine::initialize(const std::string &config_dir)
{
    config_dir_ = config_dir;

    for (auto &kv : states_)
    {
        std::string config_path = getConfigPath(kv.first, config_dir_);
        kv.second->Init(config_path);
    }
    switchToState(ControlStateMachineID::PASSIVE);
}

bool RobotStateMachine::switchToState(ControlStateMachineID target_state_id)
{
    // 检查目标状态是否存在
    if (states_.find(target_state_id) == states_.end())
    {
        std::cerr << "[RobotStateMachine] 状态不存在: " << static_cast<int>(target_state_id) << std::endl;
        return false;
    }

    // 如果目标状态就是当前状态，直接返回
    if (current_state_id_ == target_state_id)
    {
        std::cout << "cur: " << (int)current_state_id_ << ", target: " << (int)target_state_id << std::endl;
        return true;
    }

    // 检查状态转换规则
    if (current_state_id_ != ControlStateMachineID::INVALID)
    {
        // 检查状态转换规则
        bool can_switch = false;

        // passive -> default 或 test
        if (current_state_id_ == ControlStateMachineID::PASSIVE)
        {
            can_switch = (target_state_id == ControlStateMachineID::DEFAULT ||
                          target_state_id == ControlStateMachineID::RL_Stant_CONTROL ||
                          target_state_id == ControlStateMachineID::TEST);
        }
        // default -> rl, down 或 passive
        else if (current_state_id_ == ControlStateMachineID::DEFAULT)
        {
            can_switch = (target_state_id == ControlStateMachineID::RL_Stant_CONTROL ||
                          target_state_id == ControlStateMachineID::RL_Walk_CONTROL ||
                          target_state_id == ControlStateMachineID::PASSIVE||
                          target_state_id == ControlStateMachineID::RL_Robust_CONTROL );
        }
        // rl -> passive 或 down（不能切回 default）
        else if (current_state_id_ == ControlStateMachineID::RL_Stant_CONTROL)
        {
            can_switch = (target_state_id == ControlStateMachineID::PASSIVE ||
                          target_state_id == ControlStateMachineID::DOWN ||
                          target_state_id == ControlStateMachineID::RL_Walk_CONTROL ||
                          target_state_id == ControlStateMachineID::RL_Robust_CONTROL);
        }
        else if (current_state_id_ == ControlStateMachineID::RL_Walk_CONTROL)
        {
            can_switch = (target_state_id == ControlStateMachineID::PASSIVE ||
                          target_state_id == ControlStateMachineID::DOWN ||
                          target_state_id == ControlStateMachineID::RL_Stant_CONTROL ||
                          target_state_id == ControlStateMachineID::RL_Robust_CONTROL);
        }
        else if (current_state_id_ == ControlStateMachineID::RL_Robust_CONTROL)
        {
            can_switch = (target_state_id == ControlStateMachineID::PASSIVE ||
                          target_state_id == ControlStateMachineID::DOWN ||
                          target_state_id == ControlStateMachineID::RL_Walk_CONTROL ||
                          target_state_id == ControlStateMachineID::RL_Stant_CONTROL);
        }
        // down -> default 或 passive
        else if (current_state_id_ == ControlStateMachineID::DOWN)
        {
            can_switch = (target_state_id == ControlStateMachineID::DEFAULT ||
                          target_state_id == ControlStateMachineID::PASSIVE);
        }   
        // test -> passive
        else if (current_state_id_ == ControlStateMachineID::TEST)
        {
            can_switch = (target_state_id == ControlStateMachineID::PASSIVE);
        }

        if (!can_switch)
        {
            std::cerr << "[RobotStateMachine] 状态转换规则不允许: "
                      << static_cast<int>(current_state_id_)
                      << " -> "
                      << static_cast<int>(target_state_id) << std::endl;
            return false;
        }
    }

    auto target_state = states_[target_state_id];

    // 尝试退出当前状态
    if (current_state_id_ != ControlStateMachineID::INVALID)
    {
        auto current_state = states_[current_state_id_];
        if (!current_state->TryExit())
        {
            std::cerr << "[RobotStateMachine] 无法退出当前状态: " << current_state->getStateName() << std::endl;
            return false;
        }
    }

    // 尝试进入目标状态
    if (!target_state->TryEnter())
    {
        std::cerr << "[RobotStateMachine] 无法进入目标状态: " << target_state->getStateName() << std::endl;
        return false;
    }

    // 执行退出后处理
    if (current_state_id_ != ControlStateMachineID::INVALID)
    {
        auto current_state = states_[current_state_id_];
        current_state->AfterExit();
    }

    // 切换状态
    ControlStateMachineID old_state_id = current_state_id_;
    current_state_id_ = target_state_id;

    // 先打印状态切换信息
    std::cout << "[RobotStateMachine] 状态切换: "
              << static_cast<int>(old_state_id)
              << " -> "
              << static_cast<int>(target_state_id)
              << " (" << target_state->getStateName() << ")" << std::endl;

    // 初始化新状态
    try
    {
        auto state = dynamic_cast<ovinf::ControllerBase<float> *>(target_state.get());
        if (state)
        {
            state->Init();
        }
    }
    catch (const std::exception &e)
    {
        // Init失败，回滚状态
        std::cerr << "[RobotStateMachine] 状态初始化失败: " << e.what() << std::endl;
        current_state_id_ = old_state_id;
        return false;
    }

    //    if(old_state_id != current_state_id_)
    {
        // 更新数据中心的状态机编号（只有在Init成功后才更新）
        DataCenterInstance->updateStateMachineID(target_state_id);
    }

    return true;
}

ControlStateMachineID RobotStateMachine::getCurrentStateID() const
{
    return current_state_id_;
}

std::string RobotStateMachine::getCurrentStateName() const
{
    if (current_state_id_ == ControlStateMachineID::INVALID)
    {
        return "INVALID";
    }

    if (states_.find(current_state_id_) != states_.end())
    {
        return states_.at(current_state_id_)->getStateName();
    }

    return "UNKNOWN";
}

void RobotStateMachine::run()
{
    // 检查数据中心的 state_machine_id_ 是否与当前状态不同
    // 如果不同，说明有状态切换请求，执行切换
    ControlStateMachineID data_center_state = DataCenterInstance->getStateMachineIDData().read();

    // 如果数据中心的 state_machine_id_ 与当前状态不同，尝试切换
    if (data_center_state != ControlStateMachineID::INVALID && data_center_state != current_state_id_)
    {
        // 调用 switchToState 进行状态切换
        // switchToState 内部会更新数据中心的 state_machine_id_，所以这里不需要额外处理
        if (!switchToState(data_center_state))
        {
            // 如果切换失败，数据中心的 state_machine_id_ 保持不变，下一周期会重试
            return; // 切换后直接返回，下一周期再执行新状态
        }
        // 切换成功，下一周期会执行新状态
    }

        // 执行当前状态的逻辑
    if (current_state_id_ == ControlStateMachineID::INVALID)
    {
        return;
    }

    if (states_.find(current_state_id_) == states_.end())
    {
        return;
    }

    auto current_state = states_[current_state_id_];

    // 执行状态逻辑
    // auto d1 = std::chrono::high_resolution_clock::now();
    current_state->Execute();
    // auto d2 = std::chrono::high_resolution_clock::now();

    // 输出状态结果
    current_state->Output();

    // auto d3 = std::chrono::high_resolution_clock::now();
    // auto c1 = std::chrono::duration_cast<std::chrono::microseconds>(d2 - d1);
    // auto c2 = std::chrono::duration_cast<std::chrono::microseconds>(d3 - d2);

    // std::cout << "c1: " << c1.count() << ", c2: " << c2.count() << std::endl;

}

bool RobotStateMachine::canSwitchTo(ControlStateMachineID target_state_id) const
{
    if (states_.find(target_state_id) == states_.end())
    {
        return false;
    }

    // 如果当前状态无效，允许切换到任何状态（初始化时）
    if (current_state_id_ == ControlStateMachineID::INVALID)
    {
        return true;
    }

    // 如果目标状态就是当前状态，允许切换（虽然实际上不会切换）
    if (current_state_id_ == target_state_id)
    {
        return true;
    }

    // 检查状态转换规则
    // passive -> default 或 test
    if (current_state_id_ == ControlStateMachineID::PASSIVE)
    {
        return (target_state_id == ControlStateMachineID::RL_Stant_CONTROL ||
                target_state_id == ControlStateMachineID::DEFAULT ||
                target_state_id == ControlStateMachineID::RL_Robust_CONTROL);
    }

    // default -> rl, down 或 passive
    if (current_state_id_ == ControlStateMachineID::DEFAULT)
    {
        return (target_state_id == ControlStateMachineID::RL_Stant_CONTROL ||
                target_state_id == ControlStateMachineID::RL_Walk_CONTROL ||
                target_state_id == ControlStateMachineID::PASSIVE ||
                target_state_id == ControlStateMachineID::RL_Robust_CONTROL);
    }

    // rl -> passive 或 down（不能切回 default）
    if (current_state_id_ == ControlStateMachineID::RL_Stant_CONTROL)
    {
        return (target_state_id == ControlStateMachineID::PASSIVE ||
                target_state_id == ControlStateMachineID::RL_Walk_CONTROL ||
                target_state_id == ControlStateMachineID::DOWN ||
                target_state_id == ControlStateMachineID::RL_Robust_CONTROL);
    }

    if (current_state_id_ == ControlStateMachineID::RL_Walk_CONTROL)
    {
        return (target_state_id == ControlStateMachineID::RL_Stant_CONTROL ||
                target_state_id == ControlStateMachineID::PASSIVE ||
                target_state_id == ControlStateMachineID::DOWN ||
                target_state_id == ControlStateMachineID::RL_Robust_CONTROL);
    }

    // down -> default 或 passive
    if (current_state_id_ == ControlStateMachineID::RL_Robust_CONTROL)
    {
        return (target_state_id == ControlStateMachineID::DEFAULT ||
                target_state_id == ControlStateMachineID::PASSIVE)||
                target_state_id == ControlStateMachineID::RL_Stant_CONTROL||
                target_state_id == ControlStateMachineID::RL_Walk_CONTROL;
    }

    // test -> passive
    if (current_state_id_ == ControlStateMachineID::TEST)
    {
        return (target_state_id == ControlStateMachineID::PASSIVE);
    }

    // 其他情况不允许切换
    return false;
}

std::string RobotStateMachine::getStateName(ControlStateMachineID state_id) const
{
    if (state_id == ControlStateMachineID::INVALID)
    {
        return "INVALID";
    }

    if (states_.find(state_id) != states_.end())
    {
        return states_.at(state_id)->getStateName();
    }

    return "UNKNOWN";
}

std::string RobotStateMachine::getConfigPath(ControlStateMachineID state_id, const std::string &config_dir) const
{
    const std::string filename = (state_id == ControlStateMachineID::PASSIVE) ? "passive.yaml" : "robot.yaml";

    std::filesystem::path config_path = std::filesystem::path(config_dir) / filename;

    std::cout << "Yaml: " << config_path.string() << std::endl;

    return config_path.string();
}

ControlStateMachineID RobotStateMachine::mapCommandToState(RobotMessageID command) const
{
    // 根据用户指令映射到对应的状态
    // 注意：实际的状态转换还需要通过 canSwitchTo() 检查转换规则
    switch (command)
    {
    case RobotMessageID::Robot_Shutdown:
        return ControlStateMachineID::PASSIVE; // 关机 -> PASSIVE状态
    case RobotMessageID::Robot_InitPose:
    case RobotMessageID::Robot_StartMachine:
        return ControlStateMachineID::DEFAULT; // 初始化/启动 -> DEFAULT状态
    case RobotMessageID::RObot_Stand:
        return ControlStateMachineID::DOWN; // 站立/下蹲 -> DOWN状态
    case RobotMessageID::MessageTest:
        return ControlStateMachineID::TEST; // 测试 -> TEST状态
    // 其他指令不触发状态切换，由具体状态内部处理
    default:
        return ControlStateMachineID::INVALID; // 不触发状态切换
    }
}

void RobotStateMachine::loadMotorDirectionFromYamlFile(const std::string &yaml_path)
{
    YAML::Node config;
    try
    {
        config = YAML::LoadFile(yaml_path);
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(
            "Failed to load yaml file: " + yaml_path +
            ", error: " + e.what());
    }

    if (!config["joint_map"])
    {
        throw std::runtime_error(
            "YAML file does not contain 'joint_map': " + yaml_path);
    }

    const YAML::Node& joint_map = config["joint_map"];

//    auto name_to_id = DataCenterInstance->joint_name_to_model_id.read();

    size_t index = 0;
    for (auto it = joint_map.begin(); it != joint_map.end(); ++it)
    {
        const std::string joint_name = it->first.as<std::string>();
        const YAML::Node& joint_cfg = it->second;
        JointInfo info;
        info.model_id = joint_cfg["model_id"].as<int>();
        info.sign     = joint_cfg["sign"].as<int>();
        info.kp = joint_cfg["kp"].as<int>();
        info.kd = joint_cfg["kd"].as<float>();
        info.name = joint_name;
        info.index = index;
        info.angle = joint_cfg["ang"].as<double>();
        info.enable = joint_cfg["enable"].as<int>();
        DataCenterInstance->WriteJointInfoByIndex(index,info);
        std::cout << "[JointMap] "
                  << info.name
                  << " -> model_id=" << info.model_id
                  << ", sign=" << info.sign
                  << ", index=" << info.index
                     << ", ang=" << info.angle
                     << ", enable=" << info.enable
                  << std::endl;

        ++index;
    }

//    DataCenterInstance->joint_name_to_model_id.write(name_to_id);
}

// TERMINAL_MARK_123
