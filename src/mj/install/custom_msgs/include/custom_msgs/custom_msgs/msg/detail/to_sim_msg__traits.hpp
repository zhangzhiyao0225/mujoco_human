// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from custom_msgs:msg/ToSimMsg.idl
// generated code does not contain a copyright notice

#ifndef CUSTOM_MSGS__MSG__DETAIL__TO_SIM_MSG__TRAITS_HPP_
#define CUSTOM_MSGS__MSG__DETAIL__TO_SIM_MSG__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "custom_msgs/msg/detail/to_sim_msg__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace custom_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const ToSimMsg & msg,
  std::ostream & out)
{
  out << "{";
  // member: start_simulation
  {
    out << "start_simulation: ";
    rosidl_generator_traits::value_to_yaml(msg.start_simulation, out);
    out << ", ";
  }

  // member: actuators_name
  {
    if (msg.actuators_name.size() == 0) {
      out << "actuators_name: []";
    } else {
      out << "actuators_name: [";
      size_t pending_items = msg.actuators_name.size();
      for (auto item : msg.actuators_name) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: initial_joint_positions
  {
    if (msg.initial_joint_positions.size() == 0) {
      out << "initial_joint_positions: []";
    } else {
      out << "initial_joint_positions: [";
      size_t pending_items = msg.initial_joint_positions.size();
      for (auto item : msg.initial_joint_positions) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const ToSimMsg & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: start_simulation
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "start_simulation: ";
    rosidl_generator_traits::value_to_yaml(msg.start_simulation, out);
    out << "\n";
  }

  // member: actuators_name
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.actuators_name.size() == 0) {
      out << "actuators_name: []\n";
    } else {
      out << "actuators_name:\n";
      for (auto item : msg.actuators_name) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: initial_joint_positions
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.initial_joint_positions.size() == 0) {
      out << "initial_joint_positions: []\n";
    } else {
      out << "initial_joint_positions:\n";
      for (auto item : msg.initial_joint_positions) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const ToSimMsg & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace custom_msgs

namespace rosidl_generator_traits
{

[[deprecated("use custom_msgs::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const custom_msgs::msg::ToSimMsg & msg,
  std::ostream & out, size_t indentation = 0)
{
  custom_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use custom_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const custom_msgs::msg::ToSimMsg & msg)
{
  return custom_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<custom_msgs::msg::ToSimMsg>()
{
  return "custom_msgs::msg::ToSimMsg";
}

template<>
inline const char * name<custom_msgs::msg::ToSimMsg>()
{
  return "custom_msgs/msg/ToSimMsg";
}

template<>
struct has_fixed_size<custom_msgs::msg::ToSimMsg>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<custom_msgs::msg::ToSimMsg>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<custom_msgs::msg::ToSimMsg>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // CUSTOM_MSGS__MSG__DETAIL__TO_SIM_MSG__TRAITS_HPP_
