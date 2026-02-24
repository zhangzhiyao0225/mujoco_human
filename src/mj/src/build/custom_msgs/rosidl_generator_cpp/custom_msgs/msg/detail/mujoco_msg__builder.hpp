// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from custom_msgs:msg/MujocoMsg.idl
// generated code does not contain a copyright notice

#ifndef CUSTOM_MSGS__MSG__DETAIL__MUJOCO_MSG__BUILDER_HPP_
#define CUSTOM_MSGS__MSG__DETAIL__MUJOCO_MSG__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "custom_msgs/msg/detail/mujoco_msg__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace custom_msgs
{

namespace msg
{

namespace builder
{

class Init_MujocoMsg_contact_state
{
public:
  explicit Init_MujocoMsg_contact_state(::custom_msgs::msg::MujocoMsg & msg)
  : msg_(msg)
  {}
  ::custom_msgs::msg::MujocoMsg contact_state(::custom_msgs::msg::MujocoMsg::_contact_state_type arg)
  {
    msg_.contact_state = std::move(arg);
    return std::move(msg_);
  }

private:
  ::custom_msgs::msg::MujocoMsg msg_;
};

class Init_MujocoMsg_ground_reaction_force
{
public:
  Init_MujocoMsg_ground_reaction_force()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_MujocoMsg_contact_state ground_reaction_force(::custom_msgs::msg::MujocoMsg::_ground_reaction_force_type arg)
  {
    msg_.ground_reaction_force = std::move(arg);
    return Init_MujocoMsg_contact_state(msg_);
  }

private:
  ::custom_msgs::msg::MujocoMsg msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::custom_msgs::msg::MujocoMsg>()
{
  return custom_msgs::msg::builder::Init_MujocoMsg_ground_reaction_force();
}

}  // namespace custom_msgs

#endif  // CUSTOM_MSGS__MSG__DETAIL__MUJOCO_MSG__BUILDER_HPP_
