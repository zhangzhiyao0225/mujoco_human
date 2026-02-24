#include "robotControl/data_center/DataCenter.h"
#include "Sigleton.h"
#include <cstring>
#include <array>
#include <iostream>

DataCenter::DataCenter()
{
    // 初始化关节状态数组
    std::array<MotorState, MAX_JOINT_NUM> init_motor_states;
    for (auto &state : init_motor_states)
    {
        state = MotorState();
    }
    motor_states_.write(std::move(init_motor_states));

    // 初始化IMU数据
    IMUData init_imu;
    imu_data_.write(std::move(init_imu));

    // 初始化用户指令
    user_command_.write(RobotMessageID::MessageTest);

    // 初始化关节命令数组
    std::array<MotorCommand, MAX_JOINT_NUM> init_motor_commands;
    for (auto &cmd : init_motor_commands)
    {
        cmd = MotorCommand();
        cmd.enable(false); // 默认不使能
    }
    motor_commands_.write(std::move(init_motor_commands));

    // 初始化状态机编号
    state_machine_id_.write(ControlStateMachineID::INVALID);

    // 初始化关节数量（默认24，实际数量会在运行时更新）
    joint_num_.write(DEFAULT_JOINT_NUM);

    // 初始化速度指令
    VelocityCommand init_velocity_cmd;
    init_velocity_cmd.linear_x = 0.0;
    init_velocity_cmd.linear_y = 0.0;
    init_velocity_cmd.angular_z = 0.0;
    velocity_command_.write(std::move(init_velocity_cmd));
}

// ========== 状态机编号相关接口实现 ==========

void DataCenter::updateStateMachineID(ControlStateMachineID state_id)
{
    if(state_machine_id_.read() != state_id)
        state_make = true;
    state_machine_id_.write(state_id);
}

// ========== 关节数量相关接口实现 ==========

void DataCenter::updateJointNum(size_t joint_num)
{
    joint_num_.write(joint_num);
}

size_t DataCenter::getJointNum() const
{
    return joint_num_.read();
}

// ========== 速度指令相关接口实现 ==========

void DataCenter::updateVelocityCommand(double linear_x, double angular_z, double linear_y)
{
    VelocityCommand cmd;
    cmd.linear_x = linear_x;
    cmd.linear_y = linear_y;
    cmd.angular_z = angular_z;
    velocity_command_.write(std::move(cmd));
}

// ========== 电机方向相关接口实现 ==========

//void DataCenter::updateMotorSign(int motor_id, int direction)
//{
//    if (motor_id < 0 || motor_id >= MAX_JOINT_NUM)
//        throw std::out_of_range("motor_id out of range");

//    if (direction != 1 && direction != -1)
//        throw std::runtime_error("direction must be +1 or -1");

//    auto sign_arr = motor_sign.read();   // 拷贝一份
//    sign_arr[motor_id] = direction;      // 修改
//    motor_sign.write(sign_arr);           // 整体写回
//}


//bool DataCenter::getMotorDirection(int motor_id, int &direction) const
//{
//    if (motor_id < 0 || motor_id >= MAX_JOINT_NUM)
//        return false;

//    auto sign_arr = motor_sign.read();    // 拷贝
//    direction = sign_arr[motor_id];
//    return true;
//}

//void DataCenter::updateMotorModelID(size_t index, int model_id)
//{
//    if (index >= MAX_JOINT_NUM)
//        throw std::out_of_range("joint index out of range");

//    if (model_id < 0 || model_id >= MAX_JOINT_NUM)
//        throw std::out_of_range("model_id out of range");

//    auto arr = motor_model_id.read();   // 拷贝
//    arr[index] = model_id;              // 修改
//    motor_model_id.write(arr);           // 整体写回
//}


//bool DataCenter::getModelIdByJointName(const std::string& joint_name,
//                                      int& model_id) const
//{
//    auto map = joint_name_to_model_id.read();   // 注意：这是一个 value，不是指针

//    auto it = map.find(joint_name);
//    if (it == map.end())
//        return false;

//    model_id = it->second;
//    return true;
//}

bool DataCenter::GetJointInfoByName(const std::string& name, JointInfo& out_info)
{
    motor_model_id.LockRead();
    const auto* joints = motor_model_id.GetPtr();

    for (const auto& joint : *joints)
    {
        if (joint.name == name)
        {
            out_info = joint;
            motor_model_id.UnlockRead();
            return true;
        }
    }

    motor_model_id.UnlockRead();
    return false;
}

bool DataCenter::WriteJointInfoByIndex(int index, JointInfo info)
{
    if (index < 0 || index >= static_cast<int>(MAX_JOINT_NUM))
        return false;

    info.index = index;   // 🔒 数据仓库最终裁决 index

    motor_model_id.LockWrite();
    auto* joints = motor_model_id.GetPtr();

    (*joints)[index] = std::move(info);

    motor_model_id.UnlockWrite();
    return true;
}
