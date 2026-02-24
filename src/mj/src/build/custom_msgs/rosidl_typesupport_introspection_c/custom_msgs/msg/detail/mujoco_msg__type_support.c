// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from custom_msgs:msg/MujocoMsg.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "custom_msgs/msg/detail/mujoco_msg__rosidl_typesupport_introspection_c.h"
#include "custom_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "custom_msgs/msg/detail/mujoco_msg__functions.h"
#include "custom_msgs/msg/detail/mujoco_msg__struct.h"


// Include directives for member types
// Member `ground_reaction_force`
#include "rosidl_runtime_c/primitives_sequence_functions.h"

#ifdef __cplusplus
extern "C"
{
#endif

void custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__MujocoMsg_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  custom_msgs__msg__MujocoMsg__init(message_memory);
}

void custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__MujocoMsg_fini_function(void * message_memory)
{
  custom_msgs__msg__MujocoMsg__fini(message_memory);
}

size_t custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__size_function__MujocoMsg__ground_reaction_force(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__get_const_function__MujocoMsg__ground_reaction_force(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__get_function__MujocoMsg__ground_reaction_force(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__fetch_function__MujocoMsg__ground_reaction_force(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__get_const_function__MujocoMsg__ground_reaction_force(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__assign_function__MujocoMsg__ground_reaction_force(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__get_function__MujocoMsg__ground_reaction_force(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__resize_function__MujocoMsg__ground_reaction_force(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__size_function__MujocoMsg__contact_state(
  const void * untyped_member)
{
  (void)untyped_member;
  return 4;
}

const void * custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__get_const_function__MujocoMsg__contact_state(
  const void * untyped_member, size_t index)
{
  const int32_t * member =
    (const int32_t *)(untyped_member);
  return &member[index];
}

void * custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__get_function__MujocoMsg__contact_state(
  void * untyped_member, size_t index)
{
  int32_t * member =
    (int32_t *)(untyped_member);
  return &member[index];
}

void custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__fetch_function__MujocoMsg__contact_state(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const int32_t * item =
    ((const int32_t *)
    custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__get_const_function__MujocoMsg__contact_state(untyped_member, index));
  int32_t * value =
    (int32_t *)(untyped_value);
  *value = *item;
}

void custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__assign_function__MujocoMsg__contact_state(
  void * untyped_member, size_t index, const void * untyped_value)
{
  int32_t * item =
    ((int32_t *)
    custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__get_function__MujocoMsg__contact_state(untyped_member, index));
  const int32_t * value =
    (const int32_t *)(untyped_value);
  *item = *value;
}

static rosidl_typesupport_introspection_c__MessageMember custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__MujocoMsg_message_member_array[2] = {
  {
    "ground_reaction_force",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(custom_msgs__msg__MujocoMsg, ground_reaction_force),  // bytes offset in struct
    NULL,  // default value
    custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__size_function__MujocoMsg__ground_reaction_force,  // size() function pointer
    custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__get_const_function__MujocoMsg__ground_reaction_force,  // get_const(index) function pointer
    custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__get_function__MujocoMsg__ground_reaction_force,  // get(index) function pointer
    custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__fetch_function__MujocoMsg__ground_reaction_force,  // fetch(index, &value) function pointer
    custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__assign_function__MujocoMsg__ground_reaction_force,  // assign(index, value) function pointer
    custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__resize_function__MujocoMsg__ground_reaction_force  // resize(index) function pointer
  },
  {
    "contact_state",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    4,  // array size
    false,  // is upper bound
    offsetof(custom_msgs__msg__MujocoMsg, contact_state),  // bytes offset in struct
    NULL,  // default value
    custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__size_function__MujocoMsg__contact_state,  // size() function pointer
    custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__get_const_function__MujocoMsg__contact_state,  // get_const(index) function pointer
    custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__get_function__MujocoMsg__contact_state,  // get(index) function pointer
    custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__fetch_function__MujocoMsg__contact_state,  // fetch(index, &value) function pointer
    custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__assign_function__MujocoMsg__contact_state,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__MujocoMsg_message_members = {
  "custom_msgs__msg",  // message namespace
  "MujocoMsg",  // message name
  2,  // number of fields
  sizeof(custom_msgs__msg__MujocoMsg),
  custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__MujocoMsg_message_member_array,  // message members
  custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__MujocoMsg_init_function,  // function to initialize message memory (memory has to be allocated)
  custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__MujocoMsg_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__MujocoMsg_message_type_support_handle = {
  0,
  &custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__MujocoMsg_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_custom_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, custom_msgs, msg, MujocoMsg)() {
  if (!custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__MujocoMsg_message_type_support_handle.typesupport_identifier) {
    custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__MujocoMsg_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &custom_msgs__msg__MujocoMsg__rosidl_typesupport_introspection_c__MujocoMsg_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
