// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from custom_msgs:msg/ToSimMsg.idl
// generated code does not contain a copyright notice
#include "custom_msgs/msg/detail/to_sim_msg__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `actuators_name`
#include "rosidl_runtime_c/string_functions.h"
// Member `initial_joint_positions`
#include "rosidl_runtime_c/primitives_sequence_functions.h"

bool
custom_msgs__msg__ToSimMsg__init(custom_msgs__msg__ToSimMsg * msg)
{
  if (!msg) {
    return false;
  }
  // start_simulation
  // actuators_name
  if (!rosidl_runtime_c__String__Sequence__init(&msg->actuators_name, 0)) {
    custom_msgs__msg__ToSimMsg__fini(msg);
    return false;
  }
  // initial_joint_positions
  if (!rosidl_runtime_c__double__Sequence__init(&msg->initial_joint_positions, 0)) {
    custom_msgs__msg__ToSimMsg__fini(msg);
    return false;
  }
  return true;
}

void
custom_msgs__msg__ToSimMsg__fini(custom_msgs__msg__ToSimMsg * msg)
{
  if (!msg) {
    return;
  }
  // start_simulation
  // actuators_name
  rosidl_runtime_c__String__Sequence__fini(&msg->actuators_name);
  // initial_joint_positions
  rosidl_runtime_c__double__Sequence__fini(&msg->initial_joint_positions);
}

bool
custom_msgs__msg__ToSimMsg__are_equal(const custom_msgs__msg__ToSimMsg * lhs, const custom_msgs__msg__ToSimMsg * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // start_simulation
  if (lhs->start_simulation != rhs->start_simulation) {
    return false;
  }
  // actuators_name
  if (!rosidl_runtime_c__String__Sequence__are_equal(
      &(lhs->actuators_name), &(rhs->actuators_name)))
  {
    return false;
  }
  // initial_joint_positions
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->initial_joint_positions), &(rhs->initial_joint_positions)))
  {
    return false;
  }
  return true;
}

bool
custom_msgs__msg__ToSimMsg__copy(
  const custom_msgs__msg__ToSimMsg * input,
  custom_msgs__msg__ToSimMsg * output)
{
  if (!input || !output) {
    return false;
  }
  // start_simulation
  output->start_simulation = input->start_simulation;
  // actuators_name
  if (!rosidl_runtime_c__String__Sequence__copy(
      &(input->actuators_name), &(output->actuators_name)))
  {
    return false;
  }
  // initial_joint_positions
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->initial_joint_positions), &(output->initial_joint_positions)))
  {
    return false;
  }
  return true;
}

custom_msgs__msg__ToSimMsg *
custom_msgs__msg__ToSimMsg__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  custom_msgs__msg__ToSimMsg * msg = (custom_msgs__msg__ToSimMsg *)allocator.allocate(sizeof(custom_msgs__msg__ToSimMsg), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(custom_msgs__msg__ToSimMsg));
  bool success = custom_msgs__msg__ToSimMsg__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
custom_msgs__msg__ToSimMsg__destroy(custom_msgs__msg__ToSimMsg * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    custom_msgs__msg__ToSimMsg__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
custom_msgs__msg__ToSimMsg__Sequence__init(custom_msgs__msg__ToSimMsg__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  custom_msgs__msg__ToSimMsg * data = NULL;

  if (size) {
    data = (custom_msgs__msg__ToSimMsg *)allocator.zero_allocate(size, sizeof(custom_msgs__msg__ToSimMsg), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = custom_msgs__msg__ToSimMsg__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        custom_msgs__msg__ToSimMsg__fini(&data[i - 1]);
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
custom_msgs__msg__ToSimMsg__Sequence__fini(custom_msgs__msg__ToSimMsg__Sequence * array)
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
      custom_msgs__msg__ToSimMsg__fini(&array->data[i]);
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

custom_msgs__msg__ToSimMsg__Sequence *
custom_msgs__msg__ToSimMsg__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  custom_msgs__msg__ToSimMsg__Sequence * array = (custom_msgs__msg__ToSimMsg__Sequence *)allocator.allocate(sizeof(custom_msgs__msg__ToSimMsg__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = custom_msgs__msg__ToSimMsg__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
custom_msgs__msg__ToSimMsg__Sequence__destroy(custom_msgs__msg__ToSimMsg__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    custom_msgs__msg__ToSimMsg__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
custom_msgs__msg__ToSimMsg__Sequence__are_equal(const custom_msgs__msg__ToSimMsg__Sequence * lhs, const custom_msgs__msg__ToSimMsg__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!custom_msgs__msg__ToSimMsg__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
custom_msgs__msg__ToSimMsg__Sequence__copy(
  const custom_msgs__msg__ToSimMsg__Sequence * input,
  custom_msgs__msg__ToSimMsg__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(custom_msgs__msg__ToSimMsg);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    custom_msgs__msg__ToSimMsg * data =
      (custom_msgs__msg__ToSimMsg *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!custom_msgs__msg__ToSimMsg__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          custom_msgs__msg__ToSimMsg__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!custom_msgs__msg__ToSimMsg__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
