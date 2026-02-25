// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from custom_msgs:msg/ActuatorCmds.idl
// generated code does not contain a copyright notice

#ifndef CUSTOM_MSGS__MSG__DETAIL__ACTUATOR_CMDS__STRUCT_H_
#define CUSTOM_MSGS__MSG__DETAIL__ACTUATOR_CMDS__STRUCT_H_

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
// Member 'pos'
// Member 'vel'
// Member 'kp'
// Member 'kd'
// Member 'torque'
// Member 'torque_limit'
#include "rosidl_runtime_c/primitives_sequence.h"

/// Struct defined in msg/ActuatorCmds in the package custom_msgs.
/**
  * custom_msgs/msg/ActuatorCmds.msg
 */
typedef struct custom_msgs__msg__ActuatorCmds
{
  /// 每个执行器的名字，对应 MuJoCo 里面 actuator 的 name
  rosidl_runtime_c__String__Sequence actuators_name;
  /// 目标关节位置/速度
  rosidl_runtime_c__double__Sequence pos;
  rosidl_runtime_c__double__Sequence vel;
  /// PD 参数
  rosidl_runtime_c__double__Sequence kp;
  rosidl_runtime_c__double__Sequence kd;
  /// 额外扭矩偏置
  rosidl_runtime_c__double__Sequence torque;
  /// 力矩限幅（逐关节）
  rosidl_runtime_c__double__Sequence torque_limit;
} custom_msgs__msg__ActuatorCmds;

// Struct for a sequence of custom_msgs__msg__ActuatorCmds.
typedef struct custom_msgs__msg__ActuatorCmds__Sequence
{
  custom_msgs__msg__ActuatorCmds * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} custom_msgs__msg__ActuatorCmds__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CUSTOM_MSGS__MSG__DETAIL__ACTUATOR_CMDS__STRUCT_H_
