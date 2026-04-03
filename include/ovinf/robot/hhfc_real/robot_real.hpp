#ifndef ROBOT_EFC_HPP
#define ROBOT_EFC_HPP

#include <Eigen/Core>
#include <Eigen/Geometry>
#include <filesystem>
#include <mutex>
#include <thread>
#include <vector>

#include "filter/filter_factory.hpp"
#include "real_common.h"
#include "robot/base/robot_base.hpp"
#include "utils/csv_logger.hpp"
#include "data_center/DataCenter.h"

namespace ovinf {

class RobotReal : public RobotBase<float> {
  using VectorT = Eigen::Matrix<float, Eigen::Dynamic, 1>;
  friend class ObserverReal;
  friend class ExecutorReal;

 public:
  using Ptr = std::shared_ptr<RobotReal>;

 private:
  class ObserverReal : public ObserverBase {
   public:
    ObserverReal() = delete;
    ObserverReal(RobotBase<float>* robot, const YAML::Node& config, DataCenter *dc)
        : ObserverBase(robot, config), dc_(dc) {

                // Create Filter
      motor_pos_filter_ =
      FilterFactory::CreateFilter(config["motor_pos_filter"]);
      motor_vel_filter_ =
      FilterFactory::CreateFilter(config["motor_vel_filter"]);
      ang_vel_filter_ = FilterFactory::CreateFilter(config["ang_vel_filter"]);
      acc_filter_ = FilterFactory::CreateFilter(config["acc_filter"]);
      eluer_rpy_filter_ = FilterFactory::CreateFilter(config["euler_filter"]);

      log_flag_ = config["log_data"].as<bool>();
      if (log_flag_) {
        CreateLog(config);
      }
    }
    virtual bool Update() final {
      auto realrob = dynamic_cast<RobotReal*>(robot_);

      auto data = dc_->getMotorStatesData().read();
      for (size_t i = 0; i < motor_size_; ++i) {
        motor_actual_position_[i] = data[i].CurrentPosition();
        motor_actual_velocity_[i] = data[i].CurrentVelocity();
        motor_actual_current_[i] = data[i].CurrentCurrent();
      }

      motor_actual_position_ =
      motor_pos_filter_->Filter(motor_actual_position_);
      motor_actual_velocity_ =
      motor_vel_filter_->Filter(motor_actual_velocity_);

      joint_actual_position_ = motor_actual_position_;
      joint_actual_velocity_ = motor_actual_velocity_;

      // Parallel ankle
      if constexpr (true) {
        
        auto left_joint_pos = realrob->ankles_[LEFT]->ForwardKinematics(
            motor_actual_position_[LAnkleShortMotor],
            motor_actual_position_[LAnkleLongMotor]);
        auto right_joint_pos = realrob->ankles_[RIGHT]->ForwardKinematics(
            motor_actual_position_[RAnkleShortMotor],
            motor_actual_position_[RAnkleLongMotor]);
        auto left_joint_vel = realrob->ankles_[LEFT]->VelocityP2S(
            motor_actual_velocity_[LAnkleShortMotor],
            motor_actual_velocity_[LAnkleLongMotor]);
        auto right_joint_vel = realrob->ankles_[RIGHT]->VelocityP2S(
            motor_actual_velocity_[RAnkleShortMotor],
            motor_actual_velocity_[RAnkleLongMotor]);

        joint_actual_position_[LAnklePitchJoint] = left_joint_pos(0, 0);
        joint_actual_position_[LAnkleRollJoint] = left_joint_pos(1, 0);
        joint_actual_position_[RAnklePitchJoint] = right_joint_pos(0, 0);
        joint_actual_position_[RAnkleRollJoint] = right_joint_pos(1, 0);

        joint_actual_velocity_[LAnklePitchJoint] = left_joint_vel(0, 0);
        joint_actual_velocity_[LAnkleRollJoint] = left_joint_vel(1, 0);
        joint_actual_velocity_[RAnklePitchJoint] = right_joint_vel(0, 0);
        joint_actual_velocity_[RAnkleRollJoint] = right_joint_vel(1, 0);


        // Set frontend extra data
        // realrob->extra_data_->Set<"LAnklePitchPos">(
        //     joint_actual_position_[LAnklePitchJoint] / M_PI * 180.0);
        // realrob->extra_data_->Set<"LAnkleRollPos">(
        //     joint_actual_position_[LAnkleRollJoint] / M_PI * 180.0);
        // realrob->extra_data_->Set<"RAnklePitchPos">(
        //     joint_actual_position_[RAnklePitchJoint] / M_PI * 180.0);
        // realrob->extra_data_->Set<"RAnkleRollPos">(
        //     joint_actual_position_[RAnkleRollJoint] / M_PI * 180.0);

        // realrob->extra_data_->Set<"LAnklePitchVel">(
        //     joint_actual_velocity_[LAnklePitchJoint] / M_PI * 180.0);
        // realrob->extra_data_->Set<"LAnkleRollVel">(
        //     joint_actual_velocity_[LAnkleRollJoint] / M_PI * 180.0);
        // realrob->extra_data_->Set<"RAnklePitchVel">(
        //     joint_actual_velocity_[RAnklePitchJoint] / M_PI * 180.0);
        // realrob->extra_data_->Set<"RAnkleRollVel">(
        //     joint_actual_velocity_[RAnkleRollJoint] / M_PI * 180.0);
      }

      auto imu_data = dc_->getIMUDataData().read();

      euler_rpy_ = eluer_rpy_filter_->Filter(
        (VectorT(3) << imu_data.Roll(),
        imu_data.Pitch(), imu_data.Yaw())
            .finished());

    acceleration_ = acc_filter_->Filter(
        (VectorT(3) << imu_data.A_x(), imu_data.A_y(),
        imu_data.A_z())
            .finished());

    angular_velocity_ = ang_vel_filter_->Filter(
        (VectorT(3) << imu_data.W_x(),
        imu_data.W_y(), imu_data.W_z())
            .finished());

      Eigen::Matrix3f Rwb(
          Eigen::AngleAxisf(euler_rpy_[2], Eigen::Vector3f::UnitZ()) *
          Eigen::AngleAxisf(euler_rpy_[1], Eigen::Vector3f::UnitY()) *
        Eigen::AngleAxisf(euler_rpy_[0], Eigen::Vector3f::UnitX()));
      proj_gravity_ =
          VectorT(Rwb.transpose() * Eigen::Vector3f{0.0, 0.0, -1.0});

      if (log_flag_) {
        WriteLog();
      }
      return true;
    }

   private:
    inline void CreateLog(YAML::Node const& config);
    inline void WriteLog();

   private:
    FilterBase<VectorT>::Ptr motor_pos_filter_;
    FilterBase<VectorT>::Ptr motor_vel_filter_;
    FilterBase<VectorT>::Ptr ang_vel_filter_;
    FilterBase<VectorT>::Ptr acc_filter_;
    FilterBase<VectorT>::Ptr eluer_rpy_filter_;
    
    bool log_flag_ = false;
    CsvLogger::Ptr csv_logger_;
    DataCenter *dc_{};
  };

  class ExecutorReal : public ExecutorBase {
   public:
    ExecutorReal() = delete;
    ExecutorReal(RobotBase<float>* robot, const YAML::Node& config, DataCenter *dc)
        : ExecutorBase(robot, config), dc_(dc) {}

    virtual bool ExecuteJointTorque() final {
      // Deprecated
      std::cerr << "ExecuteJointTorque is deprecated." << std::endl;
      motor_target_position_ = joint_target_position_;
      motor_target_torque_ = joint_target_torque_;

      ExecuteMotorTorque();
      return true;
    }

    virtual bool ExecuteJointPosition() final {
      auto realrob = dynamic_cast<RobotReal*>(robot_);

      motor_target_position_ = joint_target_position_;
      motor_target_torque_.setZero();
      for (auto const &[joint_name, map_idx] : robot_->joint_names_)
      {
        JointInfo info;
        bool ret = dc_->GetJointInfoByName(joint_name, info);
        if (!ret)
        {
          // std::cout << "joint_name failed: " << joint_name << std::endl;
          continue;
        }else
          // std::cout << "joint_name su: " << joint_name << std::endl;

        joint_target_p_gain_[map_idx] = info.kp;
        joint_target_d_gain_[map_idx] = info.kd;
      }
      
      motor_target_p_gain_ = joint_target_p_gain_;
      motor_target_d_gain_ = joint_target_d_gain_;
      // Left ankle
      if constexpr (true) {
        auto output = realrob->ankles_[LEFT]->PDTargetS2P(
            {.serial_kp = {joint_target_p_gain_[LAnklePitchJoint],
                           joint_target_p_gain_[LAnkleRollJoint]},
             .serial_kd =
                 {
                     joint_target_d_gain_[LAnklePitchJoint],
                     joint_target_d_gain_[LAnkleRollJoint],
                 },
             .serial_q =
                 {
                     robot_->Observer()
                         ->JointActualPosition()[LAnklePitchJoint],
                     robot_->Observer()->JointActualPosition()[LAnkleRollJoint],
                 },
             .serial_target_q =
                 {
                     joint_target_position_[LAnklePitchJoint],
                     joint_target_position_[LAnkleRollJoint],
                 },
             .parallel_q =
                 {
                     robot_->Observer()
                         ->MotorActualPosition()[LAnkleShortMotor],
                     robot_->Observer()->MotorActualPosition()[LAnkleLongMotor],
                 },
             .parallel_dq = {
                 robot_->Observer()->MotorActualVelocity()[LAnkleShortMotor],
                 robot_->Observer()->MotorActualVelocity()[LAnkleLongMotor],
             }});

        motor_target_position_[LAnkleShortMotor] =
            output.parallel_target_pos(0, 0);
        motor_target_position_[LAnkleLongMotor] =
            output.parallel_target_pos(1, 0);

        motor_target_p_gain_[LAnkleShortMotor] = output.parallel_kp(0, 0);
        motor_target_p_gain_[LAnkleLongMotor] = output.parallel_kp(1, 0);

        motor_target_d_gain_[LAnkleShortMotor] = output.parallel_kd(0, 0);
        motor_target_d_gain_[LAnkleLongMotor] = output.parallel_kd(1, 0);
        
        motor_target_torque_[LAnkleShortMotor] =
            output.feedforward_torque(0, 0);
        motor_target_torque_[LAnkleLongMotor] = output.feedforward_torque(1, 0);
      }
      // Right ankle
      if constexpr (true) {
        auto output = realrob->ankles_[RIGHT]->PDTargetS2P(
            {.serial_kp = {joint_target_p_gain_[RAnklePitchJoint],
                           joint_target_p_gain_[RAnkleRollJoint]},
             .serial_kd =
                 {
                     joint_target_d_gain_[RAnklePitchJoint],
                     joint_target_d_gain_[RAnkleRollJoint],
                 },
             .serial_q =
                 {
                     robot_->Observer()
                         ->JointActualPosition()[RAnklePitchJoint],
                     robot_->Observer()->JointActualPosition()[RAnkleRollJoint],
                 },
             .serial_target_q =
                 {
                     joint_target_position_[RAnklePitchJoint],
                     joint_target_position_[RAnkleRollJoint],
                 },
             .parallel_q =
                 {
                     robot_->Observer()
                         ->MotorActualPosition()[RAnkleShortMotor],
                     robot_->Observer()->MotorActualPosition()[RAnkleLongMotor],
                 },
             .parallel_dq = {
                 robot_->Observer()->MotorActualVelocity()[RAnkleShortMotor],
                 robot_->Observer()->MotorActualVelocity()[RAnkleLongMotor],
             }});

        motor_target_position_[RAnkleShortMotor] =
            output.parallel_target_pos(0, 0);
        motor_target_position_[RAnkleLongMotor] =
            output.parallel_target_pos(1, 0);

        motor_target_p_gain_[RAnkleShortMotor] = output.parallel_kp(0, 0);
        motor_target_p_gain_[RAnkleLongMotor] = output.parallel_kp(1, 0);

        motor_target_d_gain_[RAnkleShortMotor] = output.parallel_kd(0, 0);
        motor_target_d_gain_[RAnkleLongMotor] = output.parallel_kd(1, 0);

        motor_target_torque_[RAnkleShortMotor] =
            output.feedforward_torque(0, 0);
        motor_target_torque_[RAnkleLongMotor] = output.feedforward_torque(1, 0);
      }
      ExecuteMotorPosition();
      return true;
    }

    virtual bool ExecuteMotorPosition() final {
      auto realrob = dynamic_cast<RobotReal*>(robot_);

      // motor_target_position_ = joint_target_position_;
      std::array<MotorCommand, MAX_JOINT_NUM> cd{MotorCommand()};
      
      for (auto const &[joint_name, map_idx] : robot_->joint_names_)
        {
          JointInfo info;
          bool ret = dc_->GetJointInfoByName(joint_name, info);
          if (info.enable)
          {
            cd[map_idx].TargetPosition((motor_target_position_[map_idx]  - info.angle) * info.sign );
            cd[map_idx].ModelId(info.model_id);
            cd[map_idx].Kp(motor_target_p_gain_[map_idx]);
            cd[map_idx].Kd(motor_target_d_gain_[map_idx]);
            
            cd[map_idx].enable(true);
            cd[map_idx].action(1);
            std::ostringstream oss;
            oss << "model: " << info.model_id
                << ", target pos: " << (motor_target_position_[map_idx]  - info.angle) * info.sign
                << ", dir: " << info.sign
                << ", name: " << info.name
                << ", map_index: " << map_idx
                << ", KP: " << motor_target_p_gain_[map_idx]
                << ", KD: " << motor_target_d_gain_[map_idx];
            // << ", LAnkleShortMotor pos : " << motor_target_position_[LAnkleShortMotor]
            // << ", RAnkleLongMotor Pos: " << motor_target_position_[RAnkleLongMotor]
            // << ", LAnkleShortMotor KP : " <<  motor_target_p_gain_[LAnkleShortMotor] << " KD: " << motor_target_d_gain_[LAnkleShortMotor]
            // << ", LAnkleLongMotor KP : " <<  motor_target_p_gain_[LAnkleLongMotor] << " KD: " << motor_target_d_gain_[LAnkleLongMotor]
            // << ", RAnkleShortMotor KP: " << motor_target_p_gain_[RAnkleShortMotor] << " KD: " << motor_target_d_gain_[RAnkleShortMotor] 
            // << ", RAnkleLongMotor KP: " << motor_target_p_gain_[RAnkleLongMotor] << " KD: " << motor_target_d_gain_[RAnkleLongMotor] ;
            std::string log_str = oss.str();
            // std::cout << log_str << std::endl;
            TaskLOG_INFO(log_str);
          }else
          {
            cd[map_idx].ModelId(info.model_id);
            cd[map_idx].action(1);
          }
        }


        dc_->getMotorCommandsData().write(std::move(cd));

      // Set target
      // for (size_t i = 0; i < motor_size_; ++i) {
      //   realrob->motors_[i]->SetTargetTorque(motor_target_torque_[i] *
      //                                          robot_->motor_direction_(i, 0));
      //   realrob->motors_[i]->SetTargetPosition(
      //       motor_target_position_[i] * robot_->motor_direction_(i, 0));
      //   realrob->motors_[i]->SetTargetPDGains(motor_target_p_gain_[i],
      //                                           motor_target_d_gain_[i]);
      // }
      return true;
    }

    virtual bool ExecuteMotorTorque() final {
      // Deprecated
      std::cerr << "ExecuteMotorTorque is deprecated." << std::endl;

      auto realrob = dynamic_cast<RobotReal*>(robot_);
      for (size_t i = 0; i < motor_size_; ++i) {
        // Torque limit
        if (motor_target_torque_[i] > torque_limit_[i]) {
          motor_target_torque_[i] = torque_limit_[i];
        } else if (motor_target_torque_[i] < -torque_limit_[i]) {
          motor_target_torque_[i] = -torque_limit_[i];
        }

        // Position limit
        if (robot_->Observer()->MotorActualPosition()[i] >
            motor_upper_limit_[i]) {
          motor_target_torque_[i] = 0.0;
        } else if (robot_->Observer()->MotorActualPosition()[i] <
                   motor_lower_limit_[i]) {
          motor_target_torque_[i] = 0.0;
        }
      }

      // Set target
      // for (size_t i = 0; i < motor_size_; ++i) {
      //   realrob->motors_[i]->SetTargetTorque(motor_target_torque_[i] *
      //                                          robot_->motor_direction_(i, 0));
      //   realrob->motors_[i]->SetTargetPosition(
      //       motor_target_position_[i] * robot_->motor_direction_(i, 0));
      // }
      
      return true;
    }

    virtual bool ExecuteMotorCurrent() final {
      throw std::runtime_error("ExecuteMotorCurrent is not supported");
      return false;
    }

   private:
  DataCenter *dc_{};
};

 public:
  RobotReal() = delete;
  RobotReal(const YAML::Node& config, DataCenter *dc) : RobotBase(config), dc_(dc) {
    // motors_.resize(motor_size_);
    this->observer_ = std::make_shared<ObserverReal>((RobotBase<float>*)this,
                                                    config["observer"],
                                                    dc);
    this->executor_ = std::make_shared<ExecutorReal>((RobotBase<float>*)this,
                                                    config["executor"],
                                                    dc);

    // Create ankle resolver from yaml config file
    this->ankles_.resize(2);
    this->ankles_[LEFT] = AnkleFromYaml(config["ankle_left"]);
    this->ankles_[RIGHT] = AnkleFromYaml(config["ankle_right"]);
  }
  DataCenter *GetDataCenter() { return this->dc_; }

  AnklePtr AnkleFromYaml(YAML::Node const& config) {
    return std::make_shared<AnkleT>(AnkleT::AnkleParameters{
        .l_bar1 = config["l_bar1"].as<float>(),
        .l_rod1 = config["l_rod1"].as<float>(),
        .r_a1 = Yaml2Eigen(config["r_a1"]),
        .r_b1_0 = Yaml2Eigen(config["r_b1_0"]),
        .r_c1_0 = Yaml2Eigen(config["r_c1_0"]),
        .l_bar2 = config["l_bar2"].as<float>(),
        .l_rod2 = config["l_rod2"].as<float>(),
        .r_a2 = Yaml2Eigen(config["r_a2"]),
        .r_b2_0 = Yaml2Eigen(config["r_b2_0"]),
        .r_c2_0 = Yaml2Eigen(config["r_c2_0"]),
        .r_op = Yaml2Eigen(config["r_op"]),
    });
  }

  inline VectorT Yaml2Eigen(YAML::Node const& config) {
    return Eigen::Map<VectorT>(config.as<std::vector<float>>().data(),
                               config.size());
  }
  // inline void GetDevice(const KernelBus& bus);

  // void SetExtraData(Kernel::ExtraData& extra_data) {
  //   extra_data_ = &extra_data;
  // }

  virtual void PrintInfo() final {
    for (auto const& pair : motor_names_) {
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
    for (auto const& pair : joint_names_) {
      std::cout << "Joint id: " << pair.second << " name: " << pair.first
                << std::endl;
    }
  }

 private:
  // std::vector<MotorPtr> motors_ = {};
  // ImuPtr imu_;
  // Kernel::ExtraData* extra_data_;
  std::vector<AnklePtr> ankles_;

  DataCenter *dc_{};
  };

// void RobotReal::GetDevice(const KernelBus& bus) {
//   for (size_t i = 0; i < joint_size_; ++i) {
//     motors_[i] = bus.GetDevice<MotorDevice>(i).value();
//   }
//   imu_ = bus.GetDevice<ImuDevice>(joint_size_).value();
// }

void RobotReal::ObserverReal::CreateLog(YAML::Node const& config) {
  auto now = std::chrono::system_clock::now();
  std::time_t now_time = std::chrono::system_clock::to_time_t(now);
  std::tm* now_tm = std::localtime(&now_time);
  std::stringstream ss;
  ss << std::put_time(now_tm, "%Y-%m-%d-%H-%M-%S");
  std::string current_time = ss.str();

  std::string log_dir = config["log_dir"].as<std::string>();
  std::filesystem::path config_file_path(log_dir);
  if (config_file_path.is_relative()) {
    config_file_path = canonical(config_file_path);
  }

  std::string logger_file =
      config_file_path.string() + "/" + current_time + "_extra.csv";

  if (!exists(config_file_path)) {
    create_directories(config_file_path);
  }

  // Get headers
  std::vector<std::string> headers;

  // Motor actual pos
  for (size_t i = 0; i < motor_size_; ++i) {
    headers.push_back("motor_actual_pos_" + std::to_string(i));
  }

  // Motor actual vel
  for (size_t i = 0; i < motor_size_; ++i) {
    headers.push_back("motor_actual_vel_" + std::to_string(i));
  }

  // Joint actual pos
  for (size_t i = 0; i < joint_size_; ++i) {
    headers.push_back("joint_actual_pos_" + std::to_string(i));
  }

  // Joint actual vel
  for (size_t i = 0; i < joint_size_; ++i) {
    headers.push_back("joint_actual_vel_" + std::to_string(i));
  }

  // Motor target pos
  for (size_t i = 0; i < motor_size_; ++i) {
    headers.push_back("motor_target_pos_" + std::to_string(i));
  }

  // Motor target torque
  for (size_t i = 0; i < motor_size_; ++i) {
    headers.push_back("motor_target_torque_" + std::to_string(i));
  }

  // Joint target pos
  for (size_t i = 0; i < joint_size_; ++i) {
    headers.push_back("joint_target_pos_" + std::to_string(i));
  }

  // Joint target torque
  for (size_t i = 0; i < joint_size_; ++i) {
    headers.push_back("joint_target_torque_" + std::to_string(i));
  }

  // Joint target torque
  for (size_t i = 0; i < joint_size_; ++i) {
    headers.push_back("joint_estimated_torque_" + std::to_string(i));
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

void RobotReal::ObserverReal::WriteLog() {
  std::vector<CsvLogger::Number> datas;

  const double dr = 180.0 / M_PI;

  // Motor actual pos
  for (size_t i = 0; i < motor_size_; ++i) {
    datas.push_back(motor_actual_position_[i] * dr);
  }

  // Motor actual vel
  for (size_t i = 0; i < motor_size_; ++i) {
    datas.push_back(motor_actual_velocity_[i] * dr);
  }

  // Joint actual pos
  for (size_t i = 0; i < joint_size_; ++i) {
    datas.push_back(joint_actual_position_[i] * dr);
  }

  // Joint actual vel
  for (size_t i = 0; i < joint_size_; ++i) {
    datas.push_back(joint_actual_velocity_[i] * dr);
  }

  // Motor target pos
  for (size_t i = 0; i < motor_size_; ++i) {
    datas.push_back(robot_->Executor()->MotorTargetPosition()[i] * dr);
  }

  // Motor target torque
  for (size_t i = 0; i < motor_size_; ++i) {
    datas.push_back(robot_->Executor()->MotorTargetTorque()[i]);
  }

  // Joint target pos
  for (size_t i = 0; i < joint_size_; ++i) {
    datas.push_back(robot_->Executor()->JointTargetPosition()[i] * dr);
  }

  // Joint target torque
  for (size_t i = 0; i < joint_size_; ++i) {
    datas.push_back(robot_->Executor()->JointTargetTorque()[i]);
  }
  
  
  JointInfo info;
  for (size_t i = 0; i < joint_size_; ++i) {
    dc_->GetJointInfoByIndex(i, info);
    datas.push_back(robot_->Observer()->MotorActualCurrent()[i] * 2.1);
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

  // Update extra data for datacenter
  std::cout << "Update robot external data: " << datas.size() << " values"   << std::endl;
  dc_->UpdateRobotExternalData(datas);

  csv_logger_->Write(datas);
}

}  // namespace ovinf

#endif  // !ROBOT_EFC_HPP
