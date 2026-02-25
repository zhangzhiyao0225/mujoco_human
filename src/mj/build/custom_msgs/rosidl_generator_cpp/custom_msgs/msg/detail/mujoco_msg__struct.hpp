// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from custom_msgs:msg/MujocoMsg.idl
// generated code does not contain a copyright notice

#ifndef CUSTOM_MSGS__MSG__DETAIL__MUJOCO_MSG__STRUCT_HPP_
#define CUSTOM_MSGS__MSG__DETAIL__MUJOCO_MSG__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__custom_msgs__msg__MujocoMsg __attribute__((deprecated))
#else
# define DEPRECATED__custom_msgs__msg__MujocoMsg __declspec(deprecated)
#endif

namespace custom_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct MujocoMsg_
{
  using Type = MujocoMsg_<ContainerAllocator>;

  explicit MujocoMsg_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      std::fill<typename std::array<int32_t, 4>::iterator, int32_t>(this->contact_state.begin(), this->contact_state.end(), 0l);
    }
  }

  explicit MujocoMsg_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : contact_state(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      std::fill<typename std::array<int32_t, 4>::iterator, int32_t>(this->contact_state.begin(), this->contact_state.end(), 0l);
    }
  }

  // field types and members
  using _ground_reaction_force_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _ground_reaction_force_type ground_reaction_force;
  using _contact_state_type =
    std::array<int32_t, 4>;
  _contact_state_type contact_state;

  // setters for named parameter idiom
  Type & set__ground_reaction_force(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->ground_reaction_force = _arg;
    return *this;
  }
  Type & set__contact_state(
    const std::array<int32_t, 4> & _arg)
  {
    this->contact_state = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    custom_msgs::msg::MujocoMsg_<ContainerAllocator> *;
  using ConstRawPtr =
    const custom_msgs::msg::MujocoMsg_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<custom_msgs::msg::MujocoMsg_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<custom_msgs::msg::MujocoMsg_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      custom_msgs::msg::MujocoMsg_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<custom_msgs::msg::MujocoMsg_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      custom_msgs::msg::MujocoMsg_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<custom_msgs::msg::MujocoMsg_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<custom_msgs::msg::MujocoMsg_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<custom_msgs::msg::MujocoMsg_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__custom_msgs__msg__MujocoMsg
    std::shared_ptr<custom_msgs::msg::MujocoMsg_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__custom_msgs__msg__MujocoMsg
    std::shared_ptr<custom_msgs::msg::MujocoMsg_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const MujocoMsg_ & other) const
  {
    if (this->ground_reaction_force != other.ground_reaction_force) {
      return false;
    }
    if (this->contact_state != other.contact_state) {
      return false;
    }
    return true;
  }
  bool operator!=(const MujocoMsg_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct MujocoMsg_

// alias to use template instance with default allocator
using MujocoMsg =
  custom_msgs::msg::MujocoMsg_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace custom_msgs

#endif  // CUSTOM_MSGS__MSG__DETAIL__MUJOCO_MSG__STRUCT_HPP_
