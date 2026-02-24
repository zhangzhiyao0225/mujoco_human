#pragma once

#include <string>
#include <mutex>
#include <unordered_map>
#include <queue>
#include <condition_variable>
#include <thread>
#include "PublicDefine.h"
#include "RobotCommandID.h"

enum class MessageType
{
    Unknown,
    Info,
    Warning,
    Error
};

class RobotMessage
{
public:
    RobotMessage() {

    };

    _PROPERTY(MessageType, type, MessageType::Unknown);
    _PROPERTY(RobotMessageID, ID, MessageTest);
    _PROPERTY(std::string, sender, "");
    _PROPERTY(std::string, reciver, "");
    _PROPERTY(std::string, JsonData, "");
};
