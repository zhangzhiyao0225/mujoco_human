#ifndef ROBOT_EFC_MJ_HPP
#define ROBOT_EFC_MJ_HPP

#include <filesystem>
#include <vector>

#include "filter/filter_factory.hpp"
#include "robot/base/robot_base.hpp"
#include "my_mj_common.h"
#include "utils/csv_logger.hpp"
#include <sstream>
#include <LogDefine.h>
#include "data_center/DataCenter.h"

namespace ovinf
{

  class RobotMyMj : public RobotBase<float>
  {
    using VectorT = Eigen::Matrix<float, Eigen::Dynamic, 1>;
    friend class ObserverMyMj;
    friend class ExecutorMyMj;

  public:
    using Ptr = std::shared_ptr<RobotMyMj>;

  private:
    class ObserverMyMj : public ObserverBase
    {
    public:
      ObserverMyMj() = delete;
      ObserverMyMj(RobotBase<float> *robot, const YAML::Node &config, DataCenter *dc)
          : ObserverBase(robot, config), dc_(dc)
      {
        // Create Filter
        motor_pos_filter_ =
            FilterFactory::CreateFilter(config["motor_pos_filter"]);
        motor_vel_filter_ =
            FilterFactory::CreateFilter(config["motor_vel_filter"]);
        ang_vel_filter_ = FilterFactory::CreateFilter(config["ang_vel_filter"]);
        acc_filter_ = FilterFactory::CreateFilter(config["acc_filter"]);
        eluer_rpy_filter_ = FilterFactory::CreateFilter(config["euler_filter"]);

        // Create Logger
        log_flag_ = config["log_data"].as<bool>();
        if (log_flag_)
        {
          CreateLog(config);
        }
      }

      virtual bool Update() final
      {
        auto robot_mj = dynamic_cast<RobotMyMj *>(robot_);

        auto data = dc_->getMotorStatesData().read();
        for (size_t i = 0; i < motor_size_; ++i)
        {
          motor_actual_position_[i] = data[i].CurrentPosition() * robot_->motor_direction_(i, 0);
          motor_actual_velocity_[i] = data[i].CurrentVelocity() * robot_->motor_direction_(i, 0);
          // motor_actual_position_[i] = robot_mj->motors_[i]->GetActualPosition() *
          //                             robot_->motor_direction_(i, 0);
          // motor_actual_velocity_[i] = robot_mj->motors_[i]->GetActualVelocity() *
          //                             robot_->motor_direction_(i, 0);
        }

        // motor_actual_position_ =
        //     motor_pos_filter_->Filter(motor_actual_position_);
        // motor_actual_velocity_ =
        //     motor_vel_filter_->Filter(motor_actual_velocity_);

        joint_actual_position_ = motor_actual_position_;
        joint_actual_velocity_ = motor_actual_velocity_;

        // euler_rpy_ = eluer_rpy_filter_->Filter(
        //     (VectorT(3) << robot_mj->imu_->GetRoll(), robot_mj->imu_->GetPitch(),
        //      robot_mj->imu_->GetYaw())
        //         .finished());

        // acceleration_ = acc_filter_->Filter(
        //     (VectorT(3) << robot_mj->imu_->GetAccX(), robot_mj->imu_->GetAccY(),
        //      robot_mj->imu_->GetAccZ())
        //         .finished());

        // angular_velocity_ = ang_vel_filter_->Filter(
        //     (VectorT(3) << robot_mj->imu_->GetGyroX(), robot_mj->imu_->GetGyroY(),
        //      robot_mj->imu_->GetGyroZ())
        //         .finished());

        auto imu_data = dc_->getIMUDataData().read();
        euler_rpy_[0] = imu_data.Roll();
        euler_rpy_[1] = imu_data.Pitch();
        euler_rpy_[2] = imu_data.Yaw();

        acceleration_[0] = imu_data.A_x();
        acceleration_[1] = imu_data.A_y();
        acceleration_[2] = imu_data.A_z();

        angular_velocity_[0] = imu_data.W_x();
        angular_velocity_[1] = imu_data.W_y();
        angular_velocity_[2] = imu_data.W_z();

        Eigen::Matrix3f Rwb(
            Eigen::AngleAxisf(euler_rpy_[2], Eigen::Vector3f::UnitZ()) *
            Eigen::AngleAxisf(euler_rpy_[1], Eigen::Vector3f::UnitY()) *
            Eigen::AngleAxisf(euler_rpy_[0], Eigen::Vector3f::UnitX()));
        proj_gravity_ =
            VectorT(Rwb.transpose() * Eigen::Vector3f{0.0, 0.0, -1.0});

        if (log_flag_)
        {
          WriteLog();
        }
        return true;
      }

    private:
      inline void CreateLog(YAML::Node const &config);
      inline void WriteLog();

    private:
      FilterBase<VectorT>::Ptr motor_pos_filter_;
      FilterBase<VectorT>::Ptr motor_vel_filter_;
      FilterBase<VectorT>::Ptr ang_vel_filter_;
      FilterBase<VectorT>::Ptr acc_filter_;
      FilterBase<VectorT>::Ptr eluer_rpy_filter_;
      CsvLogger::Ptr csv_logger_;

      bool log_flag_ = false;
      DataCenter *dc_{};
    };

    class ExecutorMyMj : public ExecutorBase
    {
    public:
      ExecutorMyMj() = delete;
      ExecutorMyMj(RobotBase<float> *robot, const YAML::Node &config, DataCenter *dc)
          : ExecutorBase(robot, config), dc_(dc) {}

      virtual bool ExecuteJointPosition()
      {
        motor_target_position_ = joint_target_position_;
        std::array<MotorCommand, MAX_JOINT_NUM> cd;
        for (auto const &[joint_name, map_idx] : robot_->joint_names_)
        {
          JointInfo info;
          bool ret = dc_->GetJointInfoByName(joint_name, info);
          if (ret)
          {

            cd[map_idx].TargetPosition((motor_target_position_[map_idx] + info.angle) * info.sign);
            cd[map_idx].ModelId(info.model_id);
            cd[map_idx].Kp(info.kp);
            cd[map_idx].Kd(info.kd);
            cd[map_idx].enable(true);
            std::ostringstream oss;
            oss << "model: " << info.model_id
                << ", target pos: " << (motor_target_position_[map_idx] + info.angle) * info.sign
                << ", dir: " << info.sign
                << ", name: " << info.name
                << ", KP: " << info.kp
                << ", KD: " << info.kd;

            std::string log_str = oss.str();
            // std::cout << log_str << std::endl;
            TaskLOG_INFO(log_str);
          }
        }

        dc_->getMotorCommandsData().write(std::move(cd));

        return true;
      }

      virtual bool ExecuteJointTorque() final
      {
        motor_target_position_ = joint_target_position_;
        motor_target_torque_ = joint_target_torque_;

        ExecuteMotorTorque();
        return true;
      }

      virtual bool ExecuteMotorTorque() final
      {
        auto robot_mj = dynamic_cast<RobotMyMj *>(robot_);
        for (size_t i = 0; i < motor_size_; ++i)
        {
          // Torque limit
          if (motor_target_torque_[i] > torque_limit_[i])
          {
            motor_target_torque_[i] = torque_limit_[i];
          }
          else if (motor_target_torque_[i] < -torque_limit_[i])
          {
            motor_target_torque_[i] = -torque_limit_[i];
          }

          // Position limit
          if (robot_->Observer()->MotorActualPosition()[i] >
              motor_upper_limit_[i])
          {
            motor_target_torque_[i] = 0.0;
          }
          else if (robot_->Observer()->MotorActualPosition()[i] <
                   motor_lower_limit_[i])
          {
            motor_target_torque_[i] = 0.0;
          }
        }

        //         robot_mj->motors_[i]->SetTargetTorque(motor_target_torque_[i] *
        //                                               robot_->motor_direction_(i, 0));
        //         robot_mj->motors_[i]->SetTargetPosition(motor_target_position_[i] *
        //                                                 robot_->motor_direction_(i, 0));
        return true;
      }

      virtual bool ExecuteMotorCurrent() final
      {
        throw std::runtime_error(
            "ExecuteMotorCurrent is not supported in mujoco");
        return false;
      }

    private:
      DataCenter *dc_{};
    };

  public:
    RobotMyMj() = delete;
    RobotMyMj(const YAML::Node &config, DataCenter *dc) : RobotBase(config), dc_(dc)
    {
      // motors_.resize(motor_size_);
      this->observer_ = std::make_shared<ObserverMyMj>((RobotBase<float> *)this,
                                                       config["observer"],
                                                       dc);
      this->executor_ = std::make_shared<ExecutorMyMj>((RobotBase<float> *)this,
                                                       config["executor"],
                                                       dc);
    }

    DataCenter *GetDataCenter() { return this->dc_; }
    // inline void GetDevice(const KernelBus &bus);

    // void SetExtraData(Kernel::ExtraData &extra_data)
    // {
    //   extra_data_ = &extra_data;
    // }

    virtual void PrintInfo() final
    {
      for (auto const &pair : motor_names_)
      {
        std::cout << "Motor id: " << pair.second << ", name: " << pair.first
                  << std::endl;
        std::cout << "  - direction: " << motor_direction_(pair.second, 0)
                  << std::endl;
        std::cout << "  - upper limit: "
                  << executor_->MotorUpperLimit()(pair.second, 0) << std::endl;
        std::cout << "  - lower limit: "
                  << executor_->MotorLowerLimit()(pair.second, 0) << std::endl;
        std::cout << "  - torque limit: "
                  << executor_->TorqueLimit()(pair.second, 0) << std::endl;
      }
      for (auto const &pair : joint_names_)
      {
        std::cout << "Joint id: " << pair.second << " name: " << pair.first
                  << std::endl;
      }
    }

  private:
    // std::vector<MotorPtr> motors_ = {};
    // ImuPtr imu_;
    // Kernel::ExtraData *extra_data_;
    // std::vector<AnklePtr> ankles_;
  private:
    DataCenter *dc_{};
  };

  // void RobotMyMj::GetDevice(const KernelBus &bus)
  // {
  //   for (size_t i = 0; i < motor_size_; ++i)
  //   {
  //     motors_[i] = bus.GetDevice<MotorDevice>(i).value();
  //   }

  //   imu_ = bus.GetDevice<ImuDevice>(motor_size_).value();
  // }

  void RobotMyMj::ObserverMyMj::CreateLog(YAML::Node const &config)
  {
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm *now_tm = std::localtime(&now_time);
    std::stringstream ss;
    ss << std::put_time(now_tm, "%Y-%m-%d-%H-%M-%S");
    std::string current_time = ss.str();

    std::string log_dir = config["log_dir"].as<std::string>();
    std::filesystem::path config_file_path(log_dir);
    if (config_file_path.is_relative())
    {
      config_file_path = canonical(config_file_path);
    }

    std::string logger_file =
        config_file_path.string() + "/" + current_time + "_extra.csv";

    if (!exists(config_file_path))
    {
      create_directories(config_file_path);
    }

    // Get headers
    std::vector<std::string> headers;

    // Motor actual pos
    for (size_t i = 0; i < motor_size_; ++i)
    {
      headers.push_back("motor_actual_pos_" + std::to_string(i));
    }

    // Motor actual vel
    for (size_t i = 0; i < motor_size_; ++i)
    {
      headers.push_back("motor_actual_vel_" + std::to_string(i));
    }

    // Joint actual pos
    for (size_t i = 0; i < joint_size_; ++i)
    {
      headers.push_back("joint_actual_pos_" + std::to_string(i));
    }

    // Joint actual vel
    for (size_t i = 0; i < joint_size_; ++i)
    {
      headers.push_back("joint_actual_vel_" + std::to_string(i));
    }

    // Motor target pos
    for (size_t i = 0; i < motor_size_; ++i)
    {
      headers.push_back("motor_target_pos_" + std::to_string(i));
    }

    // Motor target torque
    for (size_t i = 0; i < motor_size_; ++i)
    {
      headers.push_back("motor_target_torque_" + std::to_string(i));
    }

    // Joint target pos
    for (size_t i = 0; i < joint_size_; ++i)
    {
      headers.push_back("joint_target_pos_" + std::to_string(i));
    }

    // Joint target torque
    for (size_t i = 0; i < joint_size_; ++i)
    {
      headers.push_back("joint_target_torque_" + std::to_string(i));
    }

    for (size_t i = 0; i < joint_size_; ++i)
    {
      headers.push_back("joint_kp_" + std::to_string(i));
    }

    for (size_t i = 0; i < joint_size_; ++i)
    {
      headers.push_back("joint_kd_" + std::to_string(i));
    }
    

    // Acc
    headers.push_back("acc_x");
    headers.push_back("acc_y");
    headers.push_back("acc_z");

    // Ang vel
    headers.push_back("ang_vel_x");
    headers.push_back("ang_vel_y");
    headers.push_back("ang_vel_z");

    // Euler RPY
    headers.push_back("euler_roll");
    headers.push_back("euler_pitch");
    headers.push_back("euler_yaw");

    // Proj gravity
    headers.push_back("proj_gravity_x");
    headers.push_back("proj_gravity_y");
    headers.push_back("proj_gravity_z");

    csv_logger_ = std::make_shared<CsvLogger>(logger_file, headers);
  }

  void RobotMyMj::ObserverMyMj::WriteLog()
  {
    std::vector<CsvLogger::Number> datas;

    // Motor actual pos
    for (size_t i = 0; i < motor_size_; ++i)
    {
      datas.push_back(motor_actual_position_[i]);
    }

    // Motor actual vel
    for (size_t i = 0; i < motor_size_; ++i)
    {
      datas.push_back(motor_actual_velocity_[i]);
    }

    // Joint actual pos
    for (size_t i = 0; i < joint_size_; ++i)
    {
      datas.push_back(joint_actual_position_[i]);
    }

    // Joint actual vel
    for (size_t i = 0; i < joint_size_; ++i)
    {
      datas.push_back(joint_actual_velocity_[i]);
    }

    // Motor target pos
    for (size_t i = 0; i < motor_size_; ++i)
    {
      datas.push_back(robot_->Executor()->MotorTargetPosition()[i]);
    }

    // Motor target torque
    for (size_t i = 0; i < motor_size_; ++i)
    {
      datas.push_back(robot_->Executor()->MotorTargetTorque()[i]);
    }

    // Joint target pos
    for (size_t i = 0; i < joint_size_; ++i)
    {
      datas.push_back(robot_->Executor()->JointTargetPosition()[i]);
    }

    // Joint target torque

    for (size_t i = 0; i < joint_size_; ++i)
    {
      datas.push_back(robot_->Executor()->JointTargetTorque()[i]);
    }

    // Joint kp
    for (size_t i = 0; i < joint_size_; ++i)
    {
      datas.push_back(robot_->Executor()->JointTargetPGain()[i]);
    }

    // Joint kd
    for (size_t i = 0; i < joint_size_; ++i)
    {
      datas.push_back(robot_->Executor()->JointTargetDGain()[i]);
    }

    // Acc
    datas.push_back(acceleration_[0]);
    datas.push_back(acceleration_[1]);
    datas.push_back(acceleration_[2]);

    // Ang vel
    datas.push_back(angular_velocity_[0]);
    datas.push_back(angular_velocity_[1]);
    datas.push_back(angular_velocity_[2]);

    // Euler RPY
    datas.push_back(euler_rpy_[0]);
    datas.push_back(euler_rpy_[1]);
    datas.push_back(euler_rpy_[2]);

    // Proj gravity
    datas.push_back(proj_gravity_[0]);
    datas.push_back(proj_gravity_[1]);
    datas.push_back(proj_gravity_[2]);

    dc_->UpdateRobotExternalData(datas);

    csv_logger_->Write(datas);
  }

} // namespace ovinf

#endif // !ROBOT_EFC_MJ_HPP
