// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from custom_msgs:msg/ActuatorCmds.idl
// generated code does not contain a copyright notice

#ifndef CUSTOM_MSGS__MSG__DETAIL__ACTUATOR_CMDS__BUILDER_HPP_
#define CUSTOM_MSGS__MSG__DETAIL__ACTUATOR_CMDS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "custom_msgs/msg/detail/actuator_cmds__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace custom_msgs
{

namespace msg
{

namespace builder
{

class Init_ActuatorCmds_torque_limit
{
public:
  explicit Init_ActuatorCmds_torque_limit(::custom_msgs::msg::ActuatorCmds & msg)
  : msg_(msg)
  {}
  ::custom_msgs::msg::ActuatorCmds torque_limit(::custom_msgs::msg::ActuatorCmds::_torque_limit_type arg)
  {
    msg_.torque_limit = std::move(arg);
    return std::move(msg_);
  }

private:
  ::custom_msgs::msg::ActuatorCmds msg_;
};

class Init_ActuatorCmds_torque
{
public:
  explicit Init_ActuatorCmds_torque(::custom_msgs::msg::ActuatorCmds & msg)
  : msg_(msg)
  {}
  Init_ActuatorCmds_torque_limit torque(::custom_msgs::msg::ActuatorCmds::_torque_type arg)
  {
    msg_.torque = std::move(arg);
    return Init_ActuatorCmds_torque_limit(msg_);
  }

private:
  ::custom_msgs::msg::ActuatorCmds msg_;
};

class Init_ActuatorCmds_kd
{
public:
  explicit Init_ActuatorCmds_kd(::custom_msgs::msg::ActuatorCmds & msg)
  : msg_(msg)
  {}
  Init_ActuatorCmds_torque kd(::custom_msgs::msg::ActuatorCmds::_kd_type arg)
  {
    msg_.kd = std::move(arg);
    return Init_ActuatorCmds_torque(msg_);
  }

private:
  ::custom_msgs::msg::ActuatorCmds msg_;
};

class Init_ActuatorCmds_kp
{
public:
  explicit Init_ActuatorCmds_kp(::custom_msgs::msg::ActuatorCmds & msg)
  : msg_(msg)
  {}
  Init_ActuatorCmds_kd kp(::custom_msgs::msg::ActuatorCmds::_kp_type arg)
  {
    msg_.kp = std::move(arg);
    return Init_ActuatorCmds_kd(msg_);
  }

private:
  ::custom_msgs::msg::ActuatorCmds msg_;
};

class Init_ActuatorCmds_vel
{
public:
  explicit Init_ActuatorCmds_vel(::custom_msgs::msg::ActuatorCmds & msg)
  : msg_(msg)
  {}
  Init_ActuatorCmds_kp vel(::custom_msgs::msg::ActuatorCmds::_vel_type arg)
  {
    msg_.vel = std::move(arg);
    return Init_ActuatorCmds_kp(msg_);
  }

private:
  ::custom_msgs::msg::ActuatorCmds msg_;
};

class Init_ActuatorCmds_pos
{
public:
  explicit Init_ActuatorCmds_pos(::custom_msgs::msg::ActuatorCmds & msg)
  : msg_(msg)
  {}
  Init_ActuatorCmds_vel pos(::custom_msgs::msg::ActuatorCmds::_pos_type arg)
  {
    msg_.pos = std::move(arg);
    return Init_ActuatorCmds_vel(msg_);
  }

private:
  ::custom_msgs::msg::ActuatorCmds msg_;
};

class Init_ActuatorCmds_actuators_name
{
public:
  Init_ActuatorCmds_actuators_name()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ActuatorCmds_pos actuators_name(::custom_msgs::msg::ActuatorCmds::_actuators_name_type arg)
  {
    msg_.actuators_name = std::move(arg);
    return Init_ActuatorCmds_pos(msg_);
  }

private:
  ::custom_msgs::msg::ActuatorCmds msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::custom_msgs::msg::ActuatorCmds>()
{
  return custom_msgs::msg::builder::Init_ActuatorCmds_actuators_name();
}

}  // namespace custom_msgs

#endif  // CUSTOM_MSGS__MSG__DETAIL__ACTUATOR_CMDS__BUILDER_HPP_
