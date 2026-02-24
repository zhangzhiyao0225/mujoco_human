# generated from rosidl_generator_py/resource/_idl.py.em
# with input from custom_msgs:msg/ToSimMsg.idl
# generated code does not contain a copyright notice


# Import statements for member types

# Member 'initial_joint_positions'
import array  # noqa: E402, I100

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_ToSimMsg(type):
    """Metaclass of message 'ToSimMsg'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
    }

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('custom_msgs')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'custom_msgs.msg.ToSimMsg')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__to_sim_msg
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__to_sim_msg
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__to_sim_msg
            cls._TYPE_SUPPORT = module.type_support_msg__msg__to_sim_msg
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__to_sim_msg

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class ToSimMsg(metaclass=Metaclass_ToSimMsg):
    """Message class 'ToSimMsg'."""

    __slots__ = [
        '_start_simulation',
        '_actuators_name',
        '_initial_joint_positions',
    ]

    _fields_and_field_types = {
        'start_simulation': 'boolean',
        'actuators_name': 'sequence<string>',
        'initial_joint_positions': 'sequence<double>',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.UnboundedString()),  # noqa: E501
        rosidl_parser.definition.UnboundedSequence(rosidl_parser.definition.BasicType('double')),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.start_simulation = kwargs.get('start_simulation', bool())
        self.actuators_name = kwargs.get('actuators_name', [])
        self.initial_joint_positions = array.array('d', kwargs.get('initial_joint_positions', []))

    def __repr__(self):
        typename = self.__class__.__module__.split('.')
        typename.pop()
        typename.append(self.__class__.__name__)
        args = []
        for s, t in zip(self.__slots__, self.SLOT_TYPES):
            field = getattr(self, s)
            fieldstr = repr(field)
            # We use Python array type for fields that can be directly stored
            # in them, and "normal" sequences for everything else.  If it is
            # a type that we store in an array, strip off the 'array' portion.
            if (
                isinstance(t, rosidl_parser.definition.AbstractSequence) and
                isinstance(t.value_type, rosidl_parser.definition.BasicType) and
                t.value_type.typename in ['float', 'double', 'int8', 'uint8', 'int16', 'uint16', 'int32', 'uint32', 'int64', 'uint64']
            ):
                if len(field) == 0:
                    fieldstr = '[]'
                else:
                    assert fieldstr.startswith('array(')
                    prefix = "array('X', "
                    suffix = ')'
                    fieldstr = fieldstr[len(prefix):-len(suffix)]
            args.append(s[1:] + '=' + fieldstr)
        return '%s(%s)' % ('.'.join(typename), ', '.join(args))

    def __eq__(self, other):
        if not isinstance(other, self.__class__):
            return False
        if self.start_simulation != other.start_simulation:
            return False
        if self.actuators_name != other.actuators_name:
            return False
        if self.initial_joint_positions != other.initial_joint_positions:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def start_simulation(self):
        """Message field 'start_simulation'."""
        return self._start_simulation

    @start_simulation.setter
    def start_simulation(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'start_simulation' field must be of type 'bool'"
        self._start_simulation = value

    @builtins.property
    def actuators_name(self):
        """Message field 'actuators_name'."""
        return self._actuators_name

    @actuators_name.setter
    def actuators_name(self, value):
        if __debug__:
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 all(isinstance(v, str) for v in value) and
                 True), \
                "The 'actuators_name' field must be a set or sequence and each value of type 'str'"
        self._actuators_name = value

    @builtins.property
    def initial_joint_positions(self):
        """Message field 'initial_joint_positions'."""
        return self._initial_joint_positions

    @initial_joint_positions.setter
    def initial_joint_positions(self, value):
        if isinstance(value, array.array):
            assert value.typecode == 'd', \
                "The 'initial_joint_positions' array.array() must have the type code of 'd'"
            self._initial_joint_positions = value
            return
        if __debug__:
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 all(isinstance(v, float) for v in value) and
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'initial_joint_positions' field must be a set or sequence and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._initial_joint_positions = array.array('d', value)
