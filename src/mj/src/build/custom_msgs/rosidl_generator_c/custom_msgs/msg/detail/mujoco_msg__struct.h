// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from custom_msgs:msg/MujocoMsg.idl
// generated code does not contain a copyright notice

#ifndef CUSTOM_MSGS__MSG__DETAIL__MUJOCO_MSG__STRUCT_H_
#define CUSTOM_MSGS__MSG__DETAIL__MUJOCO_MSG__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'ground_reaction_force'
#include "rosidl_runtime_c/primitives_sequence.h"

/// Struct defined in msg/MujocoMsg in the package custom_msgs.
/**
  * custom_msgs/msg/MujocoMsg.msg
 */
typedef struct custom_msgs__msg__MujocoMsg
{
  /// 地面反力向量（12 维：4 条腿 * 每条腿 3 维力）(humanoid 下肢：6+6 上肢 6+6 腰部 1 头部 1)
  rosidl_runtime_c__double__Sequence ground_reaction_force;
  /// 每条腿的接触状态（0/1），长度固定为 4
  int32_t contact_state[4];
} custom_msgs__msg__MujocoMsg;

// Struct for a sequence of custom_msgs__msg__MujocoMsg.
typedef struct custom_msgs__msg__MujocoMsg__Sequence
{
  custom_msgs__msg__MujocoMsg * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} custom_msgs__msg__MujocoMsg__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CUSTOM_MSGS__MSG__DETAIL__MUJOCO_MSG__STRUCT_H_
