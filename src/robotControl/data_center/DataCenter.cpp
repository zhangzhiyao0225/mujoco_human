#include "robotControl/data_center/DataCenter.h"
#include "Sigleton.h"
#include <cstring>
#include <array>
#include <iostream>
#include <eigen3/Eigen/Eigen>
#include <nlohmann/json.hpp>
#include "robotControl/state_machine/RobotStateMachine.h"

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
    {
        state_machine_id_.write(state_id);
    }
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

//    auto arr = motor_models_.read();   // 拷贝
//    arr[index] = model_id;              // 修改
//    motor_models_.write(arr);           // 整体写回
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
    for (const auto& joint : motor_models_)
    {
        if (joint.name == name)
        {
            out_info = joint;
            return true;
        }
    }

    return false;
}

bool DataCenter::GetJointInfoByModelID(const int model_id, JointInfo &out_info)
{
    for (const auto& joint : motor_models_)
    {
        if (joint.model_id == model_id)
        {
            out_info = joint;
            return true;
        }
    }

    return false;
}

bool DataCenter::GetJointInfoByIndex(const int index, JointInfo &out_info)
{
    for (const auto& joint : motor_models_)
    {
        if (joint.index == index)
        {
            out_info = joint;
            return true;
        }
    }

    return false;
}

bool DataCenter::WriteJointInfoByIndex(int index, JointInfo info)
{
    if (index < 0 || index >= static_cast<int>(MAX_JOINT_NUM))
        return false;

    info.index = index;   // 🔒 数据仓库最终裁决 index

    motor_models_[index] = std::move(info);

    return true;
}

void DataCenter::UpdateCmdVel(const geometry_msgs::msg::Twist &msg)
{
    VelocityCommand cmd;
    cmd.linear_x = msg.linear.x;
    cmd.linear_y = msg.linear.y;
    cmd.angular_z = msg.angular.z;
    velocity_command_.write(std::move(cmd));
}

void DataCenter::UpdateAction(const int msg)
{
    std::cout << "ACtion: " << msg << std::endl;

    // 将Action值映射到对应的状态
    ControlStateMachineID target_state = ControlStateMachineID::INVALID;

    switch (msg)
    {
    case 0:
        target_state = ControlStateMachineID::PASSIVE; // 被动模式
        break;
    case 1:
        target_state = ControlStateMachineID::DEFAULT; // 默认模式-复位模式
        break;
    case 2:
        target_state = ControlStateMachineID::RL_Stant_CONTROL; // RL模式
        break;
    case 3:
        target_state = ControlStateMachineID::RL_Walk_CONTROL; // 测试模式
        break;
    case 4:
        target_state = ControlStateMachineID::RL_Have_CONTROL; // 下蹲模式
        break;
    default:
        // RCLCPP_WARN(rclcpp::get_logger("DataCenter"),
        //             "Unknown action code: %d", msg);
        SetRobot_Alarm("状态切换错误： 未知的状态指令");
        return; // 未知的Action值，直接返回
    }

    // 检查状态转换是否允许
    if (RobotStateMachineInstance->canSwitchTo(target_state))
    {
        // 允许切换，更新数据中心的 state_machine_id_
        // 状态机会在下一周期的 run() 中检测到变化并执行切换
        updateStateMachineID(target_state);
        std::cout << "[DataCenter] 请求切换到状态: "
                  << static_cast<int>(target_state)
                  << " (" << RobotStateMachineInstance->getStateName(target_state) << ")" << std::endl;
    }
    else
    {
        SetRobot_Alarm("状态切换错误： 不允许切换");
        // 不允许切换，打印警告信息
        std::cerr << "[DataCenter] 状态转换不允许: 当前状态 "
                  << RobotStateMachineInstance->getCurrentStateName()
                  << " 无法切换到 "
                  << RobotStateMachineInstance->getStateName(target_state) << std::endl;
    }
}

void DataCenter::StoreRobotData(RobotData &&robot_data)
{
    std::array<MotorState, MAX_JOINT_NUM> mss;

    auto& motors = robot_data.motors();
    size_t count = (motors.size() > MAX_JOINT_NUM) ? MAX_JOINT_NUM : motors.size();

    for (size_t i = 0; i < count; ++i)
    {
        auto model_id = motors[i].ModelId();
        JointInfo info;
        GetJointInfoByModelID(model_id, info);
        mss[info.index] = std::move(motors[i]);
        mss[info.index].CurrentPosition(mss[info.index].CurrentPosition() * info.sign + info.angle);
        mss[info.index].CurrentVelocity(mss[info.index].CurrentVelocity() * info.sign);
        mss[info.index].CurrentCurrent(mss[info.index].CurrentCurrent() * info.sign);
    }

    joint_num_.write(count);

    auto& imu = robot_data.imu();
    UpdateIMU_Waist(imu[0]);

    // 存储IMU数据
    imu_data_.write(std::move(robot_data.imu()[0]));

    motor_states_.write(std::move(mss));
}

std::string DataCenter::Serialize()
{
    nlohmann::json j;

    size_t joint_num = joint_num_.read();
    std::array<MotorState, MAX_JOINT_NUM> motor_states = motor_states_.read();
    for (size_t i = 0; i < joint_num; ++i)
    {
        const MotorState &motor = motor_states[i];
        std::string title = JOINT_NAMES[i];
        j[title]["JointMode"] = motor.JointMode();
        j[title]["CurrentVelocity"] = motor.CurrentVelocity();
        j[title]["TargetVelocity"] = motor.TargetVelocity();
        j[title]["CurrentPosition"] = motor.CurrentPosition();
        j[title]["TargetPosition"] = motor.TargetPosition();
        j[title]["CurrentCurrent"] = motor.CurrentCurrent();
        j[title]["TargetCurrent"] = motor.TargetCurrent();
        j[title]["TargetTorque"] = motor.TargetTorque();
        j[title]["Kp"] = motor.Kp();
        j[title]["Kd"] = motor.Kd();
    }

    IMUData imu_data = imu_data_.read();
    std::vector<double> imu(9);
    imu.emplace_back(imu_data.Roll());
    imu.emplace_back(imu_data.Pitch());
    imu.emplace_back(imu_data.Yaw());
    imu.emplace_back(imu_data.A_x());
    imu.emplace_back(imu_data.A_y());
    imu.emplace_back(imu_data.A_z());
    imu.emplace_back(imu_data.W_x());
    imu.emplace_back(imu_data.W_y());
    imu.emplace_back(imu_data.W_z());
    j["Waist_IMU"] = imu;

    return j.dump();
}

void Rot2RPY(Eigen::Matrix3f const& rot_mat, Eigen::Vector3f& res) 
{
    constexpr int row_num = 3;
    float roll_ = std::atan2(rot_mat(2, 1), rot_mat(2, 2));
    float pitch_ = std::atan2(
        -rot_mat(2, 0),
        sqrt(rot_mat(2, 1) * rot_mat(2, 1) + rot_mat(2, 2) * rot_mat(2, 2)));
    float yaw_ = std::atan2(rot_mat(1, 0), rot_mat(0, 0));
    res << roll_, pitch_, yaw_;
  }

void DataCenter::UpdateIMU_Waist(IMUData &imu)
{
    // // ===== IMU frame w.r.t body（绕 X 轴 180°）=====
    // static const Eigen::Matrix3f Rbi =
    //     (Eigen::Matrix3f() <<
    //         1,  0,  0,
    //         0, -1,  0,
    //         0,  0, -1).finished();

    // // ===== 姿态：IMU → World（ZYX: yaw-pitch-roll）=====
    // Eigen::AngleAxisf roll_aa (imu.Roll(),  Eigen::Vector3f::UnitX());
    // Eigen::AngleAxisf pitch_aa(imu.Pitch(), Eigen::Vector3f::UnitY());
    // Eigen::AngleAxisf yaw_aa  (imu.Yaw(),   Eigen::Vector3f::UnitZ());

    // Eigen::Matrix3f Rwi = yaw_aa * pitch_aa * roll_aa;
    //     // (yaw_aa * pitch_aa * roll_aa).toRotationMatrix();

    // // ===== World → Body（安装补偿）=====
    // Eigen::Matrix3f Rwb = Rwi * Rbi.transpose();

    // // ===== Rot → RPY=====
    // float roll_b  = std::atan2(Rwb(2, 1), Rwb(2, 2));
    // float pitch_b = std::atan2(
    //     -Rwb(2, 0),
    //     std::sqrt(Rwb(2, 1) * Rwb(2, 1) +
    //               Rwb(2, 2) * Rwb(2, 2)));
    // float yaw_b   = std::atan2(Rwb(1, 0), Rwb(0, 0));

    // // ===== 加速度 / 角速度（IMU → Body）=====
    // Eigen::Vector3f a_i(imu.A_x(), imu.A_y(), imu.A_z());
    // Eigen::Vector3f w_i(imu.W_x(), imu.W_y(), imu.W_z());

    // Eigen::Vector3f a_b = Rbi * a_i;
    // Eigen::Vector3f w_b = Rbi * w_i;

    // // ===== 写回 Waist IMU =====
    // imu.Roll(roll_b);
    // imu.Pitch(pitch_b);
    // imu.Yaw(yaw_b);
    // imu.A_x(a_b(0));
    // imu.A_y(a_b(1));
    // imu.A_z(a_b(2));
    // imu.W_x(w_b(0));
    // imu.W_y(w_b(1));
    // imu.W_z(w_b(2))

    Eigen::Matrix3f Rbi;
    Rbi << 1, 0, 0, 0, 1, 0, 0, 0, 1;
  
    Eigen::Matrix3f Rwi;
    Eigen::AngleAxisf roll(imu.Roll() , Eigen::Vector3f::UnitX());
    Eigen::AngleAxisf pitch(imu.Pitch(),
                            Eigen::Vector3f::UnitY());
    Eigen::AngleAxisf yaw(imu.Yaw(),
                          Eigen::Vector3f::UnitZ());
    Rwi = yaw * pitch * roll;
    Eigen::Matrix3f Rwb = Rwi * Rbi.transpose();
    Eigen::Vector3f rpy_true;
    Rot2RPY(Rwb, rpy_true);
    imu.Roll(rpy_true(0));
    imu.Pitch(rpy_true(1));
    imu.Yaw(rpy_true(2));
  
    Eigen::Vector3f a_i(imu.A_x(), imu.A_y(),
                        imu.A_z());
    Eigen::Vector3f a_b = Rbi * a_i;
    imu.A_x(a_b(0));
    imu.A_y(a_b(1));
    imu.A_x(a_b(2));
  
    Eigen::Vector3f w_i(imu.W_x(), imu.W_y(),
                        imu.W_z());
    Eigen::Vector3f w_b = Rbi * w_i;
    imu.W_x(w_b(0));
    imu.W_y(w_b(1));
    imu.W_z(w_b(2));

}
