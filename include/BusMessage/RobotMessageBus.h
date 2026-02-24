#pragma once
#include "RobotMeaasge.h"
#include "RobotMessageNode.h"

class RobotMessage;
class RobotMessageNode;

class RobotMessageBus
{
protected:
    std::unordered_map<std::string, std::shared_ptr<RobotMessageNode>> nodes;
    std::mutex manageMutex;

public:
    virtual ~RobotMessageBus() = default;

    // 注册节点
    virtual void registerNode(const std::shared_ptr<RobotMessageNode> &node) = 0;

    // 转发单播消息
    virtual void dispatchMessage(const RobotMessage &message) = 0;

    // 广播消息
    virtual void broadcast(const RobotMessage &message) = 0;

    // 发送消息到消息队列
    virtual void sendMessage(const RobotMessage &message) = 0;
};
