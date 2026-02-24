#include "robotstatustrans.hpp"
#include "LogDefine.h"
#include "RobotAction.hpp"
#include "data_center/DataCenter.h"
#include "state_machine/RobotStateMachine.h"
#include <eigen3/Eigen/Eigen>

RobotStatusTrans::RobotStatusTrans()
{
    SetRobotIMU_WaistSize(9);
    SetRobotIMU_FootSize(9);
    SetRobotMotorStateSize(24);
}
RobotStatusTrans::~RobotStatusTrans()
{
    running_ = false;
    if (worker_thread_.joinable())
        worker_thread_.join();
}

void RobotStatusTrans::UpdateCmdVel(const geometry_msgs::msg::Twist &msg)
{

    Eigen::Matrix3f R_imu_to_body;

    std::lock_guard<std::mutex> lock(mutex_);
    cmd_vel_ = msg;
    double line_x = cmd_vel_.linear.x;
    double line_y = cmd_vel_.linear.y;
    double angle_z = cmd_vel_.angular.z;

    // std::cout << "line_x: " << line_x <<  "line_y: " << line_y <<  "angle_z: " << angle_z << std::endl;

    // 将速度指令写入数据中心
    DataCenterInstance->updateVelocityCommand(line_x, angle_z, line_y);
}

void RobotStatusTrans::UpdateAction(const int msg)
{
    // 将Action值映射到对应的状态
    std::lock_guard<std::mutex> lock(mutex_);
    int action = msg;
    std::cout << "ACtion: " << action << std::endl;

    // 将Action值映射到对应的状态
    ControlStateMachineID target_state = ControlStateMachineID::INVALID;

    switch (action)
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
        RCLCPP_WARN(rclcpp::get_logger("RobotStatusTrans"),
                    "Unknown action code: %d", action);
        SetRobot_Alarm("状态切换错误： 未知的状态指令");
        return; // 未知的Action值，直接返回
    }

    // 检查状态转换是否允许
    if (RobotStateMachineInstance->canSwitchTo(target_state))
    {
        // 允许切换，更新数据中心的 state_machine_id_
        // 状态机会在下一周期的 run() 中检测到变化并执行切换
        DataCenterInstance->updateStateMachineID(target_state);
        std::cout << "[RobotStatusTrans] 请求切换到状态: "
                  << static_cast<int>(target_state)
                  << " (" << RobotStateMachineInstance->getStateName(target_state) << ")" << std::endl;
    }
    else
    {
        SetRobot_Alarm("状态切换错误： 不允许切换");
        // 不允许切换，打印警告信息
        std::cerr << "[RobotStatusTrans] 状态转换不允许: 当前状态 "
                  << RobotStateMachineInstance->getCurrentStateName()
                  << " 无法切换到 "
                  << RobotStateMachineInstance->getStateName(target_state) << std::endl;
    }
}

void RobotStatusTrans::UpdateIMU_Waist(IMUData imu)
{
    // ===== IMU frame w.r.t body（绕 X 轴 180°）=====
    static const Eigen::Matrix3f Rbi =
        (Eigen::Matrix3f() <<
            1,  0,  0,
            0, -1,  0,
            0,  0, -1).finished();

    // ===== 姿态：IMU → World（ZYX: yaw-pitch-roll）=====
    Eigen::AngleAxisf roll_aa (imu.Roll(),  Eigen::Vector3f::UnitX());
    Eigen::AngleAxisf pitch_aa(imu.Pitch(), Eigen::Vector3f::UnitY());
    Eigen::AngleAxisf yaw_aa  (imu.Yaw(),   Eigen::Vector3f::UnitZ());

    Eigen::Matrix3f Rwi =
        (yaw_aa * pitch_aa * roll_aa).toRotationMatrix();

    // ===== World → Body（安装补偿）=====
    Eigen::Matrix3f Rwb = Rwi * Rbi.transpose();

    // ===== Rot → RPY=====
    float roll_b  = std::atan2(Rwb(2, 1), Rwb(2, 2));
    float pitch_b = std::atan2(
        -Rwb(2, 0),
        std::sqrt(Rwb(2, 1) * Rwb(2, 1) +
                  Rwb(2, 2) * Rwb(2, 2)));
    float yaw_b   = std::atan2(Rwb(1, 0), Rwb(0, 0));

    // ===== 加速度 / 角速度（IMU → Body）=====
    Eigen::Vector3f a_i(imu.A_x(), imu.A_y(), imu.A_z());
    Eigen::Vector3f w_i(imu.W_x(), imu.W_y(), imu.W_z());

    Eigen::Vector3f a_b = Rbi * a_i;
    Eigen::Vector3f w_b = Rbi * w_i;

    // ===== 写回 Waist IMU =====
    UpdateItemOfRobotIMU_Waist(0, roll_b);
    UpdateItemOfRobotIMU_Waist(1, pitch_b);
    UpdateItemOfRobotIMU_Waist(2, yaw_b);
    UpdateItemOfRobotIMU_Waist(3, a_b(0));
    UpdateItemOfRobotIMU_Waist(4, a_b(1));
    UpdateItemOfRobotIMU_Waist(5, a_b(2));
    UpdateItemOfRobotIMU_Waist(6, w_b(0));
    UpdateItemOfRobotIMU_Waist(7, w_b(1));
    UpdateItemOfRobotIMU_Waist(8, w_b(2));
}

void RobotStatusTrans::UpdateIMU_Foot(IMUData imu)
{
    // ===== IMU frame w.r.t body（绕 X 轴 180°）=====
    static const Eigen::Matrix3f Rbi =
        (Eigen::Matrix3f() <<
            1,  0,  0,
            0, -1,  0,
            0,  0, -1).finished();

    // ===== 姿态：IMU → World（ZYX: yaw-pitch-roll）=====
    Eigen::AngleAxisf roll_aa (imu.Roll(),  Eigen::Vector3f::UnitX());
    Eigen::AngleAxisf pitch_aa(imu.Pitch(), Eigen::Vector3f::UnitY());
    Eigen::AngleAxisf yaw_aa  (imu.Yaw(),   Eigen::Vector3f::UnitZ());

    Eigen::Matrix3f Rwi =
        (yaw_aa * pitch_aa * roll_aa).toRotationMatrix();

    // ===== World → Body（安装补偿）=====
    Eigen::Matrix3f Rwb = Rwi * Rbi.transpose();

    // ===== Rot → RPY（融合 Rot2RPY 逻辑）=====
    float roll_b  = std::atan2(Rwb(2, 1), Rwb(2, 2));
    float pitch_b = std::atan2(
        -Rwb(2, 0),
        std::sqrt(Rwb(2, 1) * Rwb(2, 1) +
                  Rwb(2, 2) * Rwb(2, 2)));
    float yaw_b   = std::atan2(Rwb(1, 0), Rwb(0, 0));

    // ===== 加速度 / 角速度（IMU → Body）=====
    Eigen::Vector3f a_i(imu.A_x(), imu.A_y(), imu.A_z());
    Eigen::Vector3f w_i(imu.W_x(), imu.W_y(), imu.W_z());

    Eigen::Vector3f a_b = Rbi * a_i;
    Eigen::Vector3f w_b = Rbi * w_i;

    // ===== 写回 Foot IMU =====
    UpdateItemOfRobotIMU_Foot(0, roll_b);
    UpdateItemOfRobotIMU_Foot(1, pitch_b);
    UpdateItemOfRobotIMU_Foot(2, yaw_b);
    UpdateItemOfRobotIMU_Foot(3, a_b(0));
    UpdateItemOfRobotIMU_Foot(4, a_b(1));
    UpdateItemOfRobotIMU_Foot(5, a_b(2));
    UpdateItemOfRobotIMU_Foot(6, w_b(0));
    UpdateItemOfRobotIMU_Foot(7, w_b(1));
    UpdateItemOfRobotIMU_Foot(8, w_b(2));
}



std::string RobotStatusTrans::Serialize()
{
    // std::lock_guard<std::mutex> lock(mutex_);
    nlohmann::json j;

    for (size_t i = 0; i < RobotStatusTransInstance->GetListCountOfRobotMotorState(); ++i)
    {
        MotorState motor = RobotStatusTransInstance->GetItemOfRobotMotorState(i);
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
    std::vector<double> imu;
    for(size_t i = 0; i < RobotStatusTransInstance->GetListCountOfRobotIMU_Waist(); ++i)
    {
        imu.emplace_back(GetItemOfRobotIMU_Waist(i));
    }
    j["Waist_IMU"] = imu;
    return j.dump();
}

void RobotStatusTrans::loop()
{
    while (running_)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
}
