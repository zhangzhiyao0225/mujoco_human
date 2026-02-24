// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from custom_msgs:msg/ActuatorCmds.idl
// generated code does not contain a copyright notice
#include "custom_msgs/msg/detail/actuator_cmds__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `actuators_name`
#include "rosidl_runtime_c/string_functions.h"
// Member `pos`
// Member `vel`
// Member `kp`
// Member `kd`
// Member `torque`
// Member `torque_limit`
#include "rosidl_runtime_c/primitives_sequence_functions.h"

bool
custom_msgs__msg__ActuatorCmds__init(custom_msgs__msg__ActuatorCmds * msg)
{
  if (!msg) {
    return false;
  }
  // actuators_name
  if (!rosidl_runtime_c__String__Sequence__init(&msg->actuators_name, 0)) {
    custom_msgs__msg__ActuatorCmds__fini(msg);
    return false;
  }
  // pos
  if (!rosidl_runtime_c__double__Sequence__init(&msg->pos, 0)) {
    custom_msgs__msg__ActuatorCmds__fini(msg);
    return false;
  }
  // vel
  if (!rosidl_runtime_c__double__Sequence__init(&msg->vel, 0)) {
    custom_msgs__msg__ActuatorCmds__fini(msg);
    return false;
  }
  // kp
  if (!rosidl_runtime_c__double__Sequence__init(&msg->kp, 0)) {
    custom_msgs__msg__ActuatorCmds__fini(msg);
    return false;
  }
  // kd
  if (!rosidl_runtime_c__double__Sequence__init(&msg->kd, 0)) {
    custom_msgs__msg__ActuatorCmds__fini(msg);
    return false;
  }
  // torque
  if (!rosidl_runtime_c__double__Sequence__init(&msg->torque, 0)) {
    custom_msgs__msg__ActuatorCmds__fini(msg);
    return false;
  }
  // torque_limit
  if (!rosidl_runtime_c__double__Sequence__init(&msg->torque_limit, 0)) {
    custom_msgs__msg__ActuatorCmds__fini(msg);
    return false;
  }
  return true;
}

void
custom_msgs__msg__ActuatorCmds__fini(custom_msgs__msg__ActuatorCmds * msg)
{
  if (!msg) {
    return;
  }
  // actuators_name
  rosidl_runtime_c__String__Sequence__fini(&msg->actuators_name);
  // pos
  rosidl_runtime_c__double__Sequence__fini(&msg->pos);
  // vel
  rosidl_runtime_c__double__Sequence__fini(&msg->vel);
  // kp
  rosidl_runtime_c__double__Sequence__fini(&msg->kp);
  // kd
  rosidl_runtime_c__double__Sequence__fini(&msg->kd);
  // torque
  rosidl_runtime_c__double__Sequence__fini(&msg->torque);
  // torque_limit
  rosidl_runtime_c__double__Sequence__fini(&msg->torque_limit);
}

bool
custom_msgs__msg__ActuatorCmds__are_equal(const custom_msgs__msg__ActuatorCmds * lhs, const custom_msgs__msg__ActuatorCmds * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // actuators_name
  if (!rosidl_runtime_c__String__Sequence__are_equal(
      &(lhs->actuators_name), &(rhs->actuators_name)))
  {
    return false;
  }
  // pos
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->pos), &(rhs->pos)))
  {
    return false;
  }
  // vel
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->vel), &(rhs->vel)))
  {
    return false;
  }
  // kp
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->kp), &(rhs->kp)))
  {
    return false;
  }
  // kd
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->kd), &(rhs->kd)))
  {
    return false;
  }
  // torque
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->torque), &(rhs->torque)))
  {
    return false;
  }
  // torque_limit
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->torque_limit), &(rhs->torque_limit)))
  {
    return false;
  }
  return true;
}

bool
custom_msgs__msg__ActuatorCmds__copy(
  const custom_msgs__msg__ActuatorCmds * input,
  custom_msgs__msg__ActuatorCmds * output)
{
  if (!input || !output) {
    return false;
  }
  // actuators_name
  if (!rosidl_runtime_c__String__Sequence__copy(
      &(input->actuators_name), &(output->actuators_name)))
  {
    return false;
  }
  // pos
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->pos), &(output->pos)))
  {
    return false;
  }
  // vel
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->vel), &(output->vel)))
  {
    return false;
  }
  // kp
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->kp), &(output->kp)))
  {
    return false;
  }
  // kd
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->kd), &(output->kd)))
  {
    return false;
  }
  // torque
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->torque), &(output->torque)))
  {
    return false;
  }
  // torque_limit
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->torque_limit), &(output->torque_limit)))
  {
    return false;
  }
  return true;
}

custom_msgs__msg__ActuatorCmds *
custom_msgs__msg__ActuatorCmds__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  custom_msgs__msg__ActuatorCmds * msg = (custom_msgs__msg__ActuatorCmds *)allocator.allocate(sizeof(custom_msgs__msg__ActuatorCmds), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(custom_msgs__msg__ActuatorCmds));
  bool success = custom_msgs__msg__ActuatorCmds__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
custom_msgs__msg__ActuatorCmds__destroy(custom_msgs__msg__ActuatorCmds * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    custom_msgs__msg__ActuatorCmds__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
custom_msgs__msg__ActuatorCmds__Sequence__init(custom_msgs__msg__ActuatorCmds__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  custom_msgs__msg__ActuatorCmds * data = NULL;

  if (size) {
    data = (custom_msgs__msg__ActuatorCmds *)allocator.zero_allocate(size, sizeof(custom_msgs__msg__ActuatorCmds), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = custom_msgs__msg__ActuatorCmds__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        custom_msgs__msg__ActuatorCmds__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
custom_msgs__msg__ActuatorCmds__Sequence__fini(custom_msgs__msg__ActuatorCmds__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      custom_msgs__msg__ActuatorCmds__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

custom_msgs__msg__ActuatorCmds__Sequence *
custom_msgs__msg__ActuatorCmds__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  custom_msgs__msg__ActuatorCmds__Sequence * array = (custom_msgs__msg__ActuatorCmds__Sequence *)allocator.allocate(sizeof(custom_msgs__msg__ActuatorCmds__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = custom_msgs__msg__ActuatorCmds__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
custom_msgs__msg__ActuatorCmds__Sequence__destroy(custom_msgs__msg__ActuatorCmds__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    custom_msgs__msg__ActuatorCmds__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
custom_msgs__msg__ActuatorCmds__Sequence__are_equal(const custom_msgs__msg__ActuatorCmds__Sequence * lhs, const custom_msgs__msg__ActuatorCmds__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!custom_msgs__msg__ActuatorCmds__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
custom_msgs__msg__ActuatorCmds__Sequence__copy(
  const custom_msgs__msg__ActuatorCmds__Sequence * input,
  custom_msgs__msg__ActuatorCmds__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(custom_msgs__msg__ActuatorCmds);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    custom_msgs__msg__ActuatorCmds * data =
      (custom_msgs__msg__ActuatorCmds *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!custom_msgs__msg__ActuatorCmds__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          custom_msgs__msg__ActuatorCmds__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!custom_msgs__msg__ActuatorCmds__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
