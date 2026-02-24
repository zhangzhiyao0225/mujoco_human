#pragma once

#include <string>
#include <mutex>
#include <functional>
#include "RobotMeaasge.h"

class RobotMessageManger; // 前向声明

class RobotMessageNode
{
protected:
    RobotMessageManger *manage; // 总线管理类的引用

    _PROPERTY(string, NodeName, "");

public:
    // RobotMessageNode(const std::string& name);

    void setManage(RobotMessageManger *mgr);

    // 虚函数：发送单播消息
    virtual void sendMessageTo(const RobotMessage &message) = 0;

    // 虚函数：发送广播消息
    virtual void broadcastMessage(const RobotMessage &message) = 0;

    // 虚函数：接收消息
    virtual void receiveMessage(const RobotMessage &message) = 0;

    virtual ~RobotMessageNode() = default;
};
