// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from custom_msgs:msg/ToSimMsg.idl
// generated code does not contain a copyright notice

#ifndef CUSTOM_MSGS__MSG__DETAIL__TO_SIM_MSG__BUILDER_HPP_
#define CUSTOM_MSGS__MSG__DETAIL__TO_SIM_MSG__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "custom_msgs/msg/detail/to_sim_msg__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace custom_msgs
{

namespace msg
{

namespace builder
{

class Init_ToSimMsg_initial_joint_positions
{
public:
  explicit Init_ToSimMsg_initial_joint_positions(::custom_msgs::msg::ToSimMsg & msg)
  : msg_(msg)
  {}
  ::custom_msgs::msg::ToSimMsg initial_joint_positions(::custom_msgs::msg::ToSimMsg::_initial_joint_positions_type arg)
  {
    msg_.initial_joint_positions = std::move(arg);
    return std::move(msg_);
  }

private:
  ::custom_msgs::msg::ToSimMsg msg_;
};

class Init_ToSimMsg_actuators_name
{
public:
  explicit Init_ToSimMsg_actuators_name(::custom_msgs::msg::ToSimMsg & msg)
  : msg_(msg)
  {}
  Init_ToSimMsg_initial_joint_positions actuators_name(::custom_msgs::msg::ToSimMsg::_actuators_name_type arg)
  {
    msg_.actuators_name = std::move(arg);
    return Init_ToSimMsg_initial_joint_positions(msg_);
  }

private:
  ::custom_msgs::msg::ToSimMsg msg_;
};

class Init_ToSimMsg_start_simulation
{
public:
  Init_ToSimMsg_start_simulation()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ToSimMsg_actuators_name start_simulation(::custom_msgs::msg::ToSimMsg::_start_simulation_type arg)
  {
    msg_.start_simulation = std::move(arg);
    return Init_ToSimMsg_actuators_name(msg_);
  }

private:
  ::custom_msgs::msg::ToSimMsg msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::custom_msgs::msg::ToSimMsg>()
{
  return custom_msgs::msg::builder::Init_ToSimMsg_start_simulation();
}

}  // namespace custom_msgs

#endif  // CUSTOM_MSGS__MSG__DETAIL__TO_SIM_MSG__BUILDER_HPP_
