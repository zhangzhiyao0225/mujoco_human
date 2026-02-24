#pragma once

#include "rclcpp/rclcpp.hpp"
#include "PublicDefine.h"
#include "Sigleton.h"
#include <nlohmann/json.hpp>
#include <thread>
#include "geometry_msgs/msg/twist.hpp"
#include "RobotCommandID.h"
#include "robotdds/RobotRecvData.h"
#include "robotdds/RobotData.h"
#include "std_msgs/msg/int32.hpp"

class RobotStatusTrans
{
public:
    RobotStatusTrans();
    ~RobotStatusTrans();

public:

    _PROPERTY(int, RobotState,0)
    _PROPERTY(int, RobotWarn,0)
    _PROPERTY(int, RobotBattery,0)
    _PROPERTY(double,Robot_X,0.0)
    _PROPERTY(double,Robot_Y,0.0)
    _PROPERTY(double,Robot_YAW,0.0)

    _PROPERTY(double,System_State,0)
    _PROPERTY(double,Periods_Count,0)
    _PROPERTY(double,Period_Ms,0)
    _PROPERTY(double,Process_Ms,0)
    _PROPERTY(double,kernel_ms,0)

    _PROPERTY_VECTOR(double, RobotIMU_Waist, 1.0)//横滚-俯仰-航向角 线速度-x-y-z 角速度-x-y-z
    _PROPERTY_VECTOR(double, RobotIMU_Foot, 1.0)//横滚-俯仰-航向角 线速度-x-y-z 角速度-x-y-z

    _PROPERTY_VECTOR(MotorState,RobotMotorState,MotorState())

    _PROPERTY(std::string , Robot_Alarm, "")
    _PROPERTY(std::string , Robot_Heart, "OFF-Line")

public:
    // 更新数据接口
    void UpdateCmdVel(const geometry_msgs::msg::Twist &msg);
    void UpdateAction(const int msg);
    void UpdateIMU_Waist(IMUData imu);
    void UpdateIMU_Foot(IMUData imu);
    // 序列化
    std::string Serialize();

    void loop();

private:

    geometry_msgs::msg::Twist cmd_vel_;

    std::mutex mutex_;
    std::thread worker_thread_;
    bool running_ = true;

};

#define RobotStatusTransInstance Sigleton<RobotStatusTrans>::Instance()
