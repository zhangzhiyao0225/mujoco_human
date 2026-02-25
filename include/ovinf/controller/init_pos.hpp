#ifndef INIT_POS_HPP
#define INIT_POS_HPP

#include <algorithm>
#include <chrono>
#include <iostream>

#include "nodes/policy_controller_base.hpp"

namespace ovinf {

class InitPosController : public PolicyControllerBase
{
public:
  using Ptr = std::shared_ptr<InitPosController>;

  InitPosController() = delete;
  ~InitPosController() override = default;

  InitPosController(RobotBase<float>::RobotPtr robot)
      : PolicyControllerBase(robot, "Init_Pos", YAML::Node())
  {
    init_pos_  = VectorT::Zero(robot_->joint_size_);
    start_pos_ = VectorT::Zero(robot_->joint_size_);
  }

  YAML::Node const GetCfgNode(YAML::Node const& config) override
  {
    return config["RobotConfig"]["init_pos"];
  }

  void Init(YAML::Node const& cfg) override
  {
    PolicyControllerBase::Init(cfg);

    duration_ = cfg["duration"].as<float>();

    for (auto const& pair : robot_->joint_names_)
    {
      init_pos_(pair.second) =
          cfg["init_position"][pair.first].as<float>();
    }
  }


  void Init() final
  {
    counter_   = 0;
    
    start_pos_  = robot_->Observer()->JointActualPosition();
    start_time_ = std::chrono::high_resolution_clock::now();
    
    // policy_target_position_ = start_pos_;
    policy_target_position_ = robot_->Executor()->JointTargetPosition();
    ready_     = true;

    // std::cout << "[InitPosController] Enter state: "
    //           << getStateName() << ", start: " << start_pos_ << ", act: " << robot_->Observer()->JointActualPosition() << ", target: " << policy_target_position_ << std::endl;
  }

  void WarmUp() final {}

  void Step(bool set_target = true) final
  {
    if (!ready_) return;

    auto now = std::chrono::high_resolution_clock::now();
    float ratio =
        std::chrono::duration<float>(now - start_time_).count()
        / std::max(duration_, 1e-6f);

    ratio = std::min(1.0f, ratio);

    static bool ok = false;
    
    if (!ok)
    {
      ok = true;
      start_pos_ = robot_->Observer()->JointActualPosition();
      // std::cout << "step init: " << init_pos_ << ", start: " << start_pos_ << ", observer: " << robot_->Observer()->JointActualPosition() << std::endl;
    }

    policy_target_position_ =
        start_pos_ + ratio * (init_pos_ - start_pos_);

    // static int count = 0;
    // if (count ++ < 11)
    // {
    //   std::cout << "ratio: " << ratio << ", init: " << init_pos_ << ", start: " << start_pos_ << ", observer: " << robot_->Observer()->JointActualPosition() << ", target: " << policy_target_position_ << std::endl;
    // }
    
    if (set_target)
    {
      robot_->Executor()->JointTargetPosition() = (policy_target_position_);
      robot_->Executor()->JointTargetPGain() = p_gains_;
      robot_->Executor()->JointTargetDGain() = d_gains_;
    }

    // std::cout << "LAnklePitchJoint: " << robot_->Observer()->JointActualPosition()[10] * 180 / M_PI
    //             << " LAnkleRollJoint: " << robot_->Observer()->JointActualPosition()[11] * 180 / M_PI
    //    << std::endl;

  }

  void Stop() final { ready_ = false; }

private:
  VectorT init_pos_;
  VectorT start_pos_;

  std::chrono::high_resolution_clock::time_point start_time_;
  float duration_ = 0.0f;
};

} // namespace ovinf

#endif // INIT_POS_HPP
