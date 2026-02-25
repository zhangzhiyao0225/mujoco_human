#pragma once

// #include "robotstatustrans.hpp"
#include <iostream>
#include "bitbot_kernel/kernel/typedecl.h"
#include "bitbot_kernel/kernel/proc_proxy.h"
#include "data_center/DataCenter.h"

class RobotData;

namespace msgproc
{
  class RobotDataProcessor : public ::bitbot::ProcDataAdaptor<RobotDataProcessor, RobotData>
  {
  public:
    ResCodeEnumType Proc(RobotData &&data, void *userData)
    {
      DataCenterInstance->StoreRobotData(std::move(data));
//      std::cout << data.motors()[0].CurrentPosition() << std::endl;
    //   const std::array<MotorState, 24> &motors = data.motors();
    //   for (size_t i = 0; i < motors.size(); ++i)
    //   {
    //     MotorState motor = motors[i];

    //     RobotStatusTransInstance->UpdateItemOfRobotMotorState(i, motor);
    //   }
    //   //IMU
    //   std::array<IMUData, 2> imu = data.imu();
    //  RobotStatusTransInstance->UpdateIMU_Waist(imu[0]);


      // RobotStatusTransInstance->UpdateItemOfRobotIMU_Foot(0,imu[1].Roll());
      // RobotStatusTransInstance->UpdateItemOfRobotIMU_Foot(1,imu[1].Pitch());
      // RobotStatusTransInstance->UpdateItemOfRobotIMU_Foot(2,imu[1].Yaw());
      // RobotStatusTransInstance->UpdateItemOfRobotIMU_Foot(3,imu[1].A_x());
      // RobotStatusTransInstance->UpdateItemOfRobotIMU_Foot(4,imu[1].A_y());
      // RobotStatusTransInstance->UpdateItemOfRobotIMU_Foot(5,imu[1].A_z());
      // RobotStatusTransInstance->UpdateItemOfRobotIMU_Foot(6,imu[1].W_x());
      // RobotStatusTransInstance->UpdateItemOfRobotIMU_Foot(7,imu[1].W_y());
      // RobotStatusTransInstance->UpdateItemOfRobotIMU_Foot(8,imu[1].W_z());

      DataCenterInstance->SetRobot_Heart("OnLine");
      return RC_Ok;
    }
  };
}

