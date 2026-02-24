#pragma once

#include <stdint.h>
#include <vector>
#include <variant>

namespace bitbot
{
    using Number = std::variant<uint8_t, uint16_t, uint32_t, int64_t, uint64_t, double>;

    using ExtraData = std::vector<Number>;

    using EventId = uint32_t;
    using EventValue = int64_t;
    using StateId = uint32_t;

    enum class DDS_Role_Type : unsigned short
    {
        Role_Unk = 0,
        Role_Publisher = 1,
        Role_Subscriber = 2,
        Role_PubSub = Role_Publisher | Role_Subscriber,
    };

    enum class KeyboardEvent : EventValue
    {
        Down = 1,
        Up = 2
    };
}
