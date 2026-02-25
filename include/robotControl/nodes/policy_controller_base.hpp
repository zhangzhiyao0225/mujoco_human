#ifndef POLICY_CONTROLLER_BASE_HPP
#define POLICY_CONTROLLER_BASE_HPP

#include <chrono>

#include "robotControl/state_machine/IControlState.h"

#include "controller/controller_base.hpp"
#include "filter/filter_factory.hpp"
#include "ovinf/ovinf_factory.hpp"

namespace ovinf
{

  class PolicyControllerBase : public IControlState, public ControllerBase<float>
  {
  public:
    using Ptr = std::shared_ptr<PolicyControllerBase>;

    PolicyControllerBase() = delete;
    ~PolicyControllerBase() = default;

    PolicyControllerBase(RobotBase<float>::RobotPtr robot,
                         const std::string &state_name,
                         YAML::Node const &config)
        : IControlState(state_name),
          ControllerBase<float>(robot, config),
          decimation_(10)
    {
      p_gains_ = VectorT::Zero(robot_->joint_size_);
      d_gains_ = VectorT::Zero(robot_->joint_size_);
      default_position_ = VectorT::Zero(robot_->joint_size_);

      command_ = VectorT::Zero(3);
      counter_ = 0;
    }

    VectorT &GetCommand() { return command_; }
 
    virtual YAML::Node const GetCfgNode(YAML::Node const &config)
    {
      return config;
    }
 
    virtual void Init(const std::string &config_path)
    {

      YAML::Node node = YAML::LoadFile(config_path);

      Init(GetCfgNode(node));
      // (dynamic_cast<ovinf::ControllerBase<float> *>(this))->Init();

    }

//    virtual void Init(YAML::Node const &config)
//    {
//      if (inference_net_)
//      {
//        return;
//      }

//      decimation_ = (config["decimation"].as<int>());

//      target_pos_filter_ =
//          FilterFactory::CreateFilter(config["target_pos_filter"]);

//      for (auto const &pair : robot_->joint_names_)
//      {
//        p_gains_(pair.second) = config["p_gains"][pair.first].as<float>();
//        d_gains_(pair.second) = config["d_gains"][pair.first].as<float>();
//        default_position_(pair.second) =
//            config["default_position"][pair.first].as<float>();
//      }

//      inference_net_ = ovinf::PolicyFactory::CreatePolicy(config["inference"]);
//    }
    virtual void Init(YAML::Node const &config)
    {

        if (config["decimation"])
            decimation_ = config["decimation"].as<int>();

        if (config["target_pos_filter"] && target_pos_filter_ == nullptr)
            target_pos_filter_ = FilterFactory::CreateFilter(config["target_pos_filter"]);

        for (auto const &pair : robot_->joint_names_)
        {
            if (config["p_gains"] && config["p_gains"][pair.first])
                p_gains_(pair.second) = config["p_gains"][pair.first].as<float>();
            if (config["d_gains"] && config["d_gains"][pair.first])
                d_gains_(pair.second) = config["d_gains"][pair.first].as<float>();
            if (config["default_position"] && config["default_position"][pair.first])
                default_position_(pair.second) = config["default_position"][pair.first].as<float>();
        }

        if (config["inference"] && inference_net_ == nullptr)
            inference_net_ = ovinf::PolicyFactory::CreatePolicy(config["inference"]);
    }

    virtual void Execute()
    {
      robot_->Observer()->Update();
    }

    virtual void WarmOrStep()
    {
      Step();
    }

    virtual void Output()
    {
        VectorT& pgains=robot_->Executor()->MotorTargetPGain();
        VectorT& dgains=robot_->Executor()->MotorTargetDGain();
        int i = 0;
        for (auto const &pair : robot_->joint_names_)
        {
          pgains[i] = p_gains_(pair.second);
          dgains[i] = d_gains_(pair.second);
          ++i;
        }

       auto data = robot_->GetDataCenter()->getVelocityCommandData().read();
       command_[0] = data.linear_x;
       command_[1] = data.linear_y;
       command_[2] = data.angular_z;
      //  std::cout << "X: "<< command_[0] << " Y: "<< command_[1] << " Z: "<< command_[2] << std::endl;
       WarmOrStep();
//       robot_->Executor()->ExecuteJointTorque();
       robot_->Executor()->ExecuteJointPosition();
       
    }

  protected:
    int decimation_;
    bool perception_enabled_ = false;

    VectorT command_;
    size_t counter_ = 0;
    VectorT default_position_;
    ovinf::BasePolicy<float>::BasePolicyPtr inference_net_{};

    // Target filter
    FilterBase<VectorT>::Ptr target_pos_filter_;
    VectorT policy_target_position_;
  };

} // namespace ovinf

#endif // !POLICY_CONTROLLER_BASE_HPP
