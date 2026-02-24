// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from custom_msgs:msg/MujocoMsg.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "custom_msgs/msg/detail/mujoco_msg__struct.hpp"
#include "rosidl_typesupport_introspection_cpp/field_types.hpp"
#include "rosidl_typesupport_introspection_cpp/identifier.hpp"
#include "rosidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "rosidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_introspection_cpp/visibility_control.h"

namespace custom_msgs
{

namespace msg
{

namespace rosidl_typesupport_introspection_cpp
{

void MujocoMsg_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) custom_msgs::msg::MujocoMsg(_init);
}

void MujocoMsg_fini_function(void * message_memory)
{
  auto typed_message = static_cast<custom_msgs::msg::MujocoMsg *>(message_memory);
  typed_message->~MujocoMsg();
}

size_t size_function__MujocoMsg__ground_reaction_force(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<double> *>(untyped_member);
  return member->size();
}

const void * get_const_function__MujocoMsg__ground_reaction_force(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<double> *>(untyped_member);
  return &member[index];
}

void * get_function__MujocoMsg__ground_reaction_force(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<double> *>(untyped_member);
  return &member[index];
}

void fetch_function__MujocoMsg__ground_reaction_force(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__MujocoMsg__ground_reaction_force(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__MujocoMsg__ground_reaction_force(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__MujocoMsg__ground_reaction_force(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

void resize_function__MujocoMsg__ground_reaction_force(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<double> *>(untyped_member);
  member->resize(size);
}

size_t size_function__MujocoMsg__contact_state(const void * untyped_member)
{
  (void)untyped_member;
  return 4;
}

const void * get_const_function__MujocoMsg__contact_state(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<int32_t, 4> *>(untyped_member);
  return &member[index];
}

void * get_function__MujocoMsg__contact_state(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<int32_t, 4> *>(untyped_member);
  return &member[index];
}

void fetch_function__MujocoMsg__contact_state(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const int32_t *>(
    get_const_function__MujocoMsg__contact_state(untyped_member, index));
  auto & value = *reinterpret_cast<int32_t *>(untyped_value);
  value = item;
}

void assign_function__MujocoMsg__contact_state(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<int32_t *>(
    get_function__MujocoMsg__contact_state(untyped_member, index));
  const auto & value = *reinterpret_cast<const int32_t *>(untyped_value);
  item = value;
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember MujocoMsg_message_member_array[2] = {
  {
    "ground_reaction_force",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(custom_msgs::msg::MujocoMsg, ground_reaction_force),  // bytes offset in struct
    nullptr,  // default value
    size_function__MujocoMsg__ground_reaction_force,  // size() function pointer
    get_const_function__MujocoMsg__ground_reaction_force,  // get_const(index) function pointer
    get_function__MujocoMsg__ground_reaction_force,  // get(index) function pointer
    fetch_function__MujocoMsg__ground_reaction_force,  // fetch(index, &value) function pointer
    assign_function__MujocoMsg__ground_reaction_force,  // assign(index, value) function pointer
    resize_function__MujocoMsg__ground_reaction_force  // resize(index) function pointer
  },
  {
    "contact_state",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    4,  // array size
    false,  // is upper bound
    offsetof(custom_msgs::msg::MujocoMsg, contact_state),  // bytes offset in struct
    nullptr,  // default value
    size_function__MujocoMsg__contact_state,  // size() function pointer
    get_const_function__MujocoMsg__contact_state,  // get_const(index) function pointer
    get_function__MujocoMsg__contact_state,  // get(index) function pointer
    fetch_function__MujocoMsg__contact_state,  // fetch(index, &value) function pointer
    assign_function__MujocoMsg__contact_state,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers MujocoMsg_message_members = {
  "custom_msgs::msg",  // message namespace
  "MujocoMsg",  // message name
  2,  // number of fields
  sizeof(custom_msgs::msg::MujocoMsg),
  MujocoMsg_message_member_array,  // message members
  MujocoMsg_init_function,  // function to initialize message memory (memory has to be allocated)
  MujocoMsg_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t MujocoMsg_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &MujocoMsg_message_members,
  get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace custom_msgs


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<custom_msgs::msg::MujocoMsg>()
{
  return &::custom_msgs::msg::rosidl_typesupport_introspection_cpp::MujocoMsg_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, custom_msgs, msg, MujocoMsg)() {
  return &::custom_msgs::msg::rosidl_typesupport_introspection_cpp::MujocoMsg_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
