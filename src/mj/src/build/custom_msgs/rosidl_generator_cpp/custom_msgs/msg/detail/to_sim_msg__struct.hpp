// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from custom_msgs:msg/ToSimMsg.idl
// generated code does not contain a copyright notice

#ifndef CUSTOM_MSGS__MSG__DETAIL__TO_SIM_MSG__STRUCT_HPP_
#define CUSTOM_MSGS__MSG__DETAIL__TO_SIM_MSG__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__custom_msgs__msg__ToSimMsg __attribute__((deprecated))
#else
# define DEPRECATED__custom_msgs__msg__ToSimMsg __declspec(deprecated)
#endif

namespace custom_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct ToSimMsg_
{
  using Type = ToSimMsg_<ContainerAllocator>;

  explicit ToSimMsg_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->start_simulation = false;
    }
  }

  explicit ToSimMsg_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->start_simulation = false;
    }
  }

  // field types and members
  using _start_simulation_type =
    bool;
  _start_simulation_type start_simulation;
  using _actuators_name_type =
    std::vector<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>>>;
  _actuators_name_type actuators_name;
  using _initial_joint_positions_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _initial_joint_positions_type initial_joint_positions;

  // setters for named parameter idiom
  Type & set__start_simulation(
    const bool & _arg)
  {
    this->start_simulation = _arg;
    return *this;
  }
  Type & set__actuators_name(
    const std::vector<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>>> & _arg)
  {
    this->actuators_name = _arg;
    return *this;
  }
  Type & set__initial_joint_positions(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->initial_joint_positions = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    custom_msgs::msg::ToSimMsg_<ContainerAllocator> *;
  using ConstRawPtr =
    const custom_msgs::msg::ToSimMsg_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<custom_msgs::msg::ToSimMsg_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<custom_msgs::msg::ToSimMsg_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      custom_msgs::msg::ToSimMsg_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<custom_msgs::msg::ToSimMsg_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      custom_msgs::msg::ToSimMsg_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<custom_msgs::msg::ToSimMsg_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<custom_msgs::msg::ToSimMsg_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<custom_msgs::msg::ToSimMsg_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__custom_msgs__msg__ToSimMsg
    std::shared_ptr<custom_msgs::msg::ToSimMsg_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__custom_msgs__msg__ToSimMsg
    std::shared_ptr<custom_msgs::msg::ToSimMsg_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ToSimMsg_ & other) const
  {
    if (this->start_simulation != other.start_simulation) {
      return false;
    }
    if (this->actuators_name != other.actuators_name) {
      return false;
    }
    if (this->initial_joint_positions != other.initial_joint_positions) {
      return false;
    }
    return true;
  }
  bool operator!=(const ToSimMsg_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ToSimMsg_

// alias to use template instance with default allocator
using ToSimMsg =
  custom_msgs::msg::ToSimMsg_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace custom_msgs

#endif  // CUSTOM_MSGS__MSG__DETAIL__TO_SIM_MSG__STRUCT_HPP_
