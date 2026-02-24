#pragma once

#include "robotstatustrans.hpp"
#include <iostream>
#include "bitbot_kernel/kernel/typedecl.h"
#include "bitbot_kernel/kernel/proc_proxy.h"
 
namespace msgproc
{
  class RobotDataProcessor : public ::bitbot::ProcDataAdaptor<RobotDataProcessor, RobotData>
  {
  public:
    ResCodeEnumType Proc(RobotData &&data, void *userData)
    {
//      std::cout << data.motors()[0].CurrentPosition() << std::endl;
      const std::array<MotorState, 24> &motors = data.motors();
      for (size_t i = 0; i < motors.size(); ++i)
      {
        int model_id = motors[i].ModelId();
        RobotStatusTransInstance->UpdateItemOfRobotMotorState(i, motors[i]);
      }
      //IMU
      std::array<IMUData, 2> imu = data.imu();
    //  RobotStatusTransInstance->UpdateIMU_Waist(imu[0]);
//      RobotStatusTransInstance->UpdateIMU_Foot(imu[1]);

      RobotStatusTransInstance->UpdateItemOfRobotIMU_Waist(0,imu[0].Roll());
      RobotStatusTransInstance->UpdateItemOfRobotIMU_Waist(1,imu[0].Pitch());
      RobotStatusTransInstance->UpdateItemOfRobotIMU_Waist(2,imu[0].Yaw());
      RobotStatusTransInstance->UpdateItemOfRobotIMU_Waist(3,imu[0].A_x());
      RobotStatusTransInstance->UpdateItemOfRobotIMU_Waist(4,imu[0].A_y());
      RobotStatusTransInstance->UpdateItemOfRobotIMU_Waist(5,imu[0].A_z());
      RobotStatusTransInstance->UpdateItemOfRobotIMU_Waist(6,imu[0].W_x());
      RobotStatusTransInstance->UpdateItemOfRobotIMU_Waist(7,imu[0].W_y());
      RobotStatusTransInstance->UpdateItemOfRobotIMU_Waist(8,imu[0].W_z());

      RobotStatusTransInstance->UpdateItemOfRobotIMU_Foot(0,imu[0].Roll());
      RobotStatusTransInstance->UpdateItemOfRobotIMU_Foot(1,imu[0].Pitch());
      RobotStatusTransInstance->UpdateItemOfRobotIMU_Foot(2,imu[0].Yaw());
      RobotStatusTransInstance->UpdateItemOfRobotIMU_Foot(3,imu[0].A_x());
      RobotStatusTransInstance->UpdateItemOfRobotIMU_Foot(4,imu[0].A_y());
      RobotStatusTransInstance->UpdateItemOfRobotIMU_Foot(5,imu[0].A_z());
      RobotStatusTransInstance->UpdateItemOfRobotIMU_Foot(6,imu[0].W_x());
      RobotStatusTransInstance->UpdateItemOfRobotIMU_Foot(7,imu[0].W_y());
      RobotStatusTransInstance->UpdateItemOfRobotIMU_Foot(8,imu[0].W_z());

      RobotStatusTransInstance->SetRobot_Heart("OnLine");
      return RC_Ok;
    }
  };
}

