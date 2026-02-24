// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from custom_msgs:msg/ToSimMsg.idl
// generated code does not contain a copyright notice

#ifndef CUSTOM_MSGS__MSG__DETAIL__TO_SIM_MSG__STRUCT_H_
#define CUSTOM_MSGS__MSG__DETAIL__TO_SIM_MSG__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'actuators_name'
#include "rosidl_runtime_c/string.h"
// Member 'initial_joint_positions'
#include "rosidl_runtime_c/primitives_sequence.h"

/// Struct defined in msg/ToSimMsg in the package custom_msgs.
/**
  * custom_msgs/msg/ToSimMsg.msg
 */
typedef struct custom_msgs__msg__ToSimMsg
{
  /// 是否开始仿真 / 是否执行初始化动作
  bool start_simulation;
  /// 需要重置的执行器/关节名字（还是 actuator 名字）
  rosidl_runtime_c__String__Sequence actuators_name;
  /// 对应每个 actuator（或关节）的初始关节角
  rosidl_runtime_c__double__Sequence initial_joint_positions;
} custom_msgs__msg__ToSimMsg;

// Struct for a sequence of custom_msgs__msg__ToSimMsg.
typedef struct custom_msgs__msg__ToSimMsg__Sequence
{
  custom_msgs__msg__ToSimMsg * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} custom_msgs__msg__ToSimMsg__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CUSTOM_MSGS__MSG__DETAIL__TO_SIM_MSG__STRUCT_H_
